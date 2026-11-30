from unittest import mock

from openpilot.common.hardware.comma import modem
from openpilot.common.hardware.comma.modem import Modem, State
from openpilot.common.test import OpenpilotTestCase

IMEI = "866123456789012"
ICCID = "8982300000000017365"
VERSION = "EG25GGBR07A08M2G"


class TestIdentityWithoutSim(OpenpilotTestCase):
  def _initialize(self, m: Modem, iccid: str, imei: str = IMEI) -> tuple[State, list[dict]]:
    identity = {"imei": imei, "iccid": iccid, "mcc_mnc": "", "modem_version": VERSION}
    published: list[dict] = []

    def publish(**kwargs):
      m.S.update(kwargs)
      published.append(kwargs)

    with mock.patch.object(modem.os.path, "exists", return_value=True), \
         mock.patch.object(m, "_ppp"), \
         mock.patch.object(m, "_init_at_channel", return_value=True), \
         mock.patch.object(m, "_read_identity", return_value=identity), \
         mock.patch.object(m, "_at", return_value=[]), \
         mock.patch.object(m, "_read_param", return_value=""), \
         mock.patch.object(m, "_publish_state", side_effect=publish):
      return m._do_initializing(), published

  def test_imei_is_published_without_a_sim(self):
    m = Modem()
    state, published = self._initialize(m, iccid="")
    assert state == State.INITIALIZING  # still waiting for a SIM
    assert published == [{"imei": IMEI, "modem_version": VERSION}]
    assert m.S["iccid"] == ""

  def test_state_is_not_rewritten_on_every_retry(self):
    m = Modem()
    self._initialize(m, iccid="")
    _, published = self._initialize(m, iccid="")
    assert published == []

  def test_nothing_is_published_without_an_imei(self):
    m = Modem()
    state, published = self._initialize(m, iccid="", imei="")
    assert state == State.INITIALIZING
    assert published == []

  def test_with_a_sim_the_whole_identity_is_published(self):
    m = Modem()
    state, published = self._initialize(m, iccid=ICCID)
    assert state == State.SEARCHING
    assert published[-1]["iccid"] == ICCID and published[-1]["imei"] == IMEI
