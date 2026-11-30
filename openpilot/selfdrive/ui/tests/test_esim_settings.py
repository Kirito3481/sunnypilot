import time
from pathlib import Path
from types import SimpleNamespace

import numpy as np

from openpilot.common import qrcode
from openpilot.common.esim import lpa
from openpilot.common.esim.base import LPABase, Profile, WEBBING_ICCID_PREFIX
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.ui.sunnypilot.layouts.settings.esim import profile_actions, scan_image, sim_status, sorted_profiles, visible_frame_crop
from openpilot.selfdrive.ui.translations.potools import parse_po
from openpilot.system.ui.lib.cellular_manager import CellularManager
from openpilot.system.ui.lib.multilang import TRANSLATIONS_DIR

CODE = "LPA:1$rsp.example.com$ABCDE-12345-FGHIJ-67890"
EID = "89049032123451234512345678901235"
SCREEN = (2160, 1080)

COMMA = Profile(iccid=WEBBING_ICCID_PREFIX + "000000000001", nickname="", enabled=True, provider="Webbing")
CARRIER = Profile(iccid="8982000000000000002", nickname="work", enabled=False, provider="Carrier")
OTHER = Profile(iccid="8982000000000000003", nickname="", enabled=False, provider="Another")


def qr_image(data: str, module_px: int) -> np.ndarray:
  raw = data.encode()
  version = next(v for v in range(1, 21) if 4 + (8 if v <= 9 else 16) + len(raw) * 8 <= qrcode._capacity(v) * 8)
  modules = np.pad(np.array(qrcode._Qr(version, raw).modules), 4)
  return np.where(np.repeat(np.repeat(modules, module_px, axis=0), module_px, axis=1), 0, 255).astype(np.uint8)


def camera_frame(code: np.ndarray, at: tuple[int, int] | None = None, width: int = 1928, height: int = 1208, stride: int = 2048):
  """A driver camera frame with a code in it. Frames are NV12: the brightness of every pixel first,
  each row padded to the stride, then the colour."""
  luma = np.full((height, stride), 90, dtype=np.uint8)
  x, y = at if at is not None else ((width - code.shape[1]) // 2, (height - code.shape[0]) // 2)
  luma[y:y + code.shape[0], x:x + code.shape[1]] = code
  data = np.concatenate((luma.ravel(), np.full(height // 2 * stride, 128, dtype=np.uint8)))
  return SimpleNamespace(data=data, width=width, height=height, stride=stride)


class TestScanner(OpenpilotTestCase):
  def test_middle_of_the_frame_is_on_screen(self):
    assert visible_frame_crop(1928, 1208, *SCREEN) == (360, 302, 1208, 604)

  def test_crop_has_the_shape_of_the_screen(self):
    for view in (SCREEN, (1920, 1080), (1000, 1000)):
      _, _, width, height = visible_frame_crop(1928, 1208, *view)
      assert abs(width / height - view[0] / view[1]) < 0.01

  def test_without_zoom_the_whole_frame_is_on_screen(self):
    assert visible_frame_crop(1928, 1208, *SCREEN, zoom=1.0) == (0, 0, 1928, 1208)

  def test_code_on_screen_is_read(self):
    frame = camera_frame(qr_image(CODE, 6))
    assert qrcode.decode(scan_image(frame, *SCREEN)) == CODE

  def test_code_outside_the_screen_is_not_read(self):
    frame = camera_frame(qr_image(CODE, 6), at=(20, 20))
    assert qrcode.decode(scan_image(frame, *SCREEN)) is None

  def test_scan_image_is_a_copy(self):
    frame = camera_frame(qr_image(CODE, 6))
    image = scan_image(frame, *SCREEN)
    frame.data[:] = 0  # the camera writes the next picture into the same buffer
    assert qrcode.decode(image) == CODE


class TestProfiles(OpenpilotTestCase):
  def test_comma_prime_profile_is_only_switched_to(self):
    assert profile_actions(COMMA) == (False, False, False)
    assert profile_actions(Profile(COMMA.iccid, "", False, "Webbing")) == (True, False, False)

  def test_profile_in_use_is_not_deleted(self):
    assert profile_actions(Profile(CARRIER.iccid, "work", True, "Carrier")) == (False, True, False)

  def test_other_profile_can_be_switched_renamed_and_deleted(self):
    assert profile_actions(CARRIER) == (True, True, True)

  def test_order_does_not_depend_on_the_profile_in_use(self):
    profiles = [CARRIER, OTHER, COMMA]
    expected = [COMMA, OTHER, CARRIER]  # comma prime, then by name: "Another", "work"
    assert sorted_profiles(profiles) == expected
    switched = [Profile(p.iccid, p.nickname, p.iccid == CARRIER.iccid, p.provider) for p in profiles]
    assert [p.iccid for p in sorted_profiles(switched)] == [p.iccid for p in expected]


class TestSimStatus(OpenpilotTestCase):
  def test_esim_without_profiles(self):
    assert sim_status(True, False, CARRIER.iccid) == "No profiles"

  def test_not_known_yet(self):
    assert sim_status(None, False, "") == "Loading..."

  def test_modem_does_not_answer(self):
    assert sim_status(None, True, "") == "Could not read the SIM"

  def test_no_sim_in_the_device(self):
    assert sim_status(False, False, "") == "No SIM card"

  def test_ordinary_sim(self):
    assert sim_status(False, False, "8982300000000017365") == "Not an eSIM (...7365)"


class FakeLPA(LPABase):
  def __init__(self, euicc: bool = True, eid: str = EID):
    self.euicc = euicc
    self.eid = eid
    self.eid_reads = 0
    self.fail_eid = False
    self.fail = False

  def is_euicc(self) -> bool:
    if self.fail:
      raise OSError("modem does not answer")
    return self.euicc

  def list_profiles(self) -> list[Profile]:
    return [COMMA, CARRIER]

  def get_eid(self) -> str:
    self.eid_reads += 1
    if self.fail_eid:
      raise RuntimeError("no answer")
    return self.eid

  def get_active_profile(self) -> Profile | None:
    return None

  def delete_profile(self, iccid: str) -> None:
    pass

  def download_profile(self, qr: str, nickname: str | None = None) -> None:
    pass

  def nickname_profile(self, iccid: str, nickname: str) -> None:
    pass

  def switch_profile(self, iccid: str) -> None:
    pass


class TestCellularManager(OpenpilotTestCase):
  def _manager(self, fake: FakeLPA) -> CellularManager:
    manager = CellularManager()
    manager._lpa = fake
    return manager

  @staticmethod
  def _poll(manager: CellularManager):
    manager._poll_profiles()
    deadline = time.monotonic() + 5
    while not manager._callback_queue and time.monotonic() < deadline:
      time.sleep(0.01)
    manager._last_profile_poll = time.monotonic()  # handle the result without starting the next poll
    manager.process_callbacks()

  def test_eid_is_read_once(self):
    fake = FakeLPA()
    manager = self._manager(fake)
    assert manager.eid == ""
    self._poll(manager)
    self._poll(manager)
    assert manager.eid == EID
    assert fake.eid_reads == 1
    assert [p.iccid for p in manager.profiles] == [COMMA.iccid, CARRIER.iccid]

  def test_sim_without_esim_has_no_eid(self):
    fake = FakeLPA(euicc=False)
    manager = self._manager(fake)
    self._poll(manager)
    assert manager.is_euicc is False
    assert manager.eid == ""
    assert fake.eid_reads == 0

  def test_profiles_are_listed_when_the_eid_cannot_be_read(self):
    fake = FakeLPA()
    fake.fail_eid = True
    manager = self._manager(fake)
    self._poll(manager)
    assert manager.eid == ""
    assert len(manager.profiles) == 2
    assert not manager.poll_failed

    self._poll(manager)  # not asked for again every few seconds
    assert fake.eid_reads == 1

  def test_eid_is_read_again_for_another_sim(self):
    fake = FakeLPA()
    manager = self._manager(fake)
    self._poll(manager)

    fake.euicc = False  # reported once: taken for a glitch until the next poll confirms it
    self._poll(manager)
    self._poll(manager)
    assert manager.eid == ""

    fake.euicc, fake.eid = True, "89033023000000000000000000000001"
    self._poll(manager)
    assert manager.eid == fake.eid

  def test_failed_poll_is_reported_until_one_works(self):
    fake = FakeLPA()
    fake.fail = True
    manager = self._manager(fake)
    self._poll(manager)
    assert manager.poll_failed
    assert manager.is_euicc is None

    fake.fail = False
    self._poll(manager)
    assert not manager.poll_failed
    assert manager.is_euicc is True


class TestErrorTexts(OpenpilotTestCase):
  def test_esim_errors_are_in_the_translation_template(self):
    _, entries = parse_po(Path(str(TRANSLATIONS_DIR)) / "app.pot")
    msgids = {entry.msgid for entry in entries}
    for text in (*lpa.BPP_ERROR_MESSAGES.values(), *lpa.ES9P_ERROR_MESSAGES.values()):
      assert text in msgids, text
