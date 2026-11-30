"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import threading
from collections.abc import Callable

import numpy as np
import pyray as rl

from openpilot.cereal import log
from openpilot.cereal.visionipc import VisionStreamType
from openpilot.common import qrcode
from openpilot.common.esim.base import Profile
from openpilot.common.esim.lpa import parse_lpa_activation_code
from openpilot.common.swaglog import cloudlog
from openpilot.selfdrive.ui.onroad.cameraview import CameraView
from openpilot.selfdrive.ui.ui_state import ui_state, device
from openpilot.system.ui.lib.application import gui_app, FontWeight, TextAlignment, TextAlignmentVertical
from openpilot.system.ui.lib.cellular_manager import CellularManager
from openpilot.system.ui.lib.multilang import tr, tr_noop
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.sunnypilot.lib.styles import style
from openpilot.system.ui.widgets import DialogResult, Widget
from openpilot.system.ui.widgets.button import Button, ButtonStyle
from openpilot.system.ui.widgets.confirm_dialog import ConfirmDialog, alert_dialog
from openpilot.system.ui.widgets.keyboard import Keyboard
from openpilot.system.ui.widgets.label import gui_label
from openpilot.system.ui.widgets.list_view import BUTTON_BORDER_RADIUS, BUTTON_FONT_SIZE, BUTTON_HEIGHT, BUTTON_WIDTH, text_item
from openpilot.system.ui.widgets.network import NavButton
from openpilot.system.ui.widgets.scroller_tici import Scroller

NetworkType = log.DeviceState.NetworkType

NICKNAME_MAX_LENGTH = 64  # the eUICC stores up to 64 bytes, and the keyboard types one byte per character

# The scanner shows the middle of the driver camera picture enlarged, and looks for a code in
# exactly that part: a code held in front of the camera is small in the full wide-angle picture.
SCAN_ZOOM = 2.0
SCAN_INTERVAL_S = 0.25
SCAN_TIMEOUT_S = 60  # the device does not start driving while the driver camera view is open
INVALID_CODE_S = 1.5

NAV_TOP = 20
NAV_BOTTOM = 20
ADD_BUTTON_WIDTH = 450
NOTICE_HEIGHT = 70
BUTTON_SPACING = 20
ACTIVE_ICON_SIZE = 50


def visible_frame_crop(frame_width: int, frame_height: int, view_width: float, view_height: float,
                       zoom: float = SCAN_ZOOM) -> tuple[int, int, int, int]:
  """The part of a camera frame, as (x, y, width, height), that the scanner has on screen."""
  frame_aspect = frame_width / frame_height
  view_aspect = view_width / view_height
  zoom_x = min(frame_aspect / view_aspect, 1.0) * zoom
  zoom_y = min(view_aspect / frame_aspect, 1.0) * zoom
  width = min(frame_width, round(frame_width / zoom_x))
  height = min(frame_height, round(frame_height / zoom_y))
  return (frame_width - width) // 2, (frame_height - height) // 2, width, height


def scan_image(frame, view_width: float, view_height: float) -> np.ndarray:
  """Grayscale copy of the part of a camera frame that is on screen."""
  luma = np.frombuffer(frame.data, dtype=np.uint8, count=frame.height * frame.stride).reshape(frame.height, frame.stride)
  x, y, width, height = visible_frame_crop(frame.width, frame.height, view_width, view_height)
  return luma[y:y + height, x:x + width].copy()  # the camera reuses the buffer while the copy is searched


def profile_actions(profile: Profile) -> tuple[bool, bool, bool]:
  """Whether a profile can be switched to, renamed and deleted.

  The profile in use cannot be deleted, and the comma prime profile is neither renamed nor deleted.
  """
  return not profile.enabled, not profile.is_comma, not profile.enabled and not profile.is_comma


def sim_status(is_euicc: bool | None, poll_failed: bool, iccid: str) -> str:
  """What to show in place of the profiles when there are none."""
  if is_euicc:
    return tr("No profiles")
  if poll_failed:
    return tr("Could not read the SIM")
  if is_euicc is None:
    return tr("Loading...")
  if not iccid:
    return tr("No SIM card")
  return tr("Not an eSIM (...{})").format(iccid[-4:])


def sorted_profiles(profiles: list[Profile]) -> list[Profile]:
  """Profiles in a fixed order, comma prime first, so rows do not move when the active one changes."""
  return sorted(profiles, key=lambda p: (not p.is_comma, (p.nickname or p.provider).lower(), p.iccid))


class _ScanCameraView(CameraView):
  def _calc_frame_matrix(self, rect: rl.Rectangle) -> np.ndarray:
    matrix = super()._calc_frame_matrix(rect)
    matrix[0, 0] *= SCAN_ZOOM
    matrix[1, 1] *= SCAN_ZOOM
    return matrix


class EsimQrScanner(Widget):
  """Full-screen driver camera view that looks for the QR code of an eSIM profile."""
  GUIDE_SIZE = 560
  HINT_HEIGHT = 170

  def __init__(self, on_code: Callable[[str], None]):
    super().__init__()
    self._on_code = on_code
    self._camera_view: _ScanCameraView | None = _ScanCameraView("camerad", VisionStreamType.VISION_STREAM_CABIN)
    self._cancel_button = Button(lambda: tr("Cancel"), self._close)

    self._scan_thread: threading.Thread | None = None
    self._scan_result: str | None = None
    self._last_scan_time = 0.0
    self._invalid_code_until = 0.0
    self._deadline = 0.0
    self._code: str | None = None
    self._timed_out = False

  def show_event(self):
    super().show_event()
    # the infrared LEDs glare on a phone screen
    ui_state.params.put_bool("DisableDriverCameraIR", True)
    ui_state.params.put_bool("IsDriverViewEnabled", True)
    self._deadline = rl.get_time() + SCAN_TIMEOUT_S

  def hide_event(self):
    super().hide_event()
    ui_state.params.put_bool("IsDriverViewEnabled", False)
    ui_state.params.put_bool("DisableDriverCameraIR", False)
    if self._camera_view is not None:
      self._camera_view.close()
      self._camera_view.shader = None  # close() runs once more when the view is deleted
      self._camera_view = None

  def _close(self):
    gui_app.pop_widget()

  def _update_state(self):
    super()._update_state()
    # nobody touches the screen while holding a code up to it
    device._reset_interactive_timeout()

    now = rl.get_time()
    if now > self._deadline:
      self._timed_out = True
      return

    view = self._camera_view
    if self._code is not None or view is None or not view.frame or now < self._invalid_code_until:
      return

    if self._scan_thread is not None:
      if self._scan_thread.is_alive():
        return
      self._scan_thread = None
      data = self._scan_result
      if data is not None:
        try:
          parse_lpa_activation_code(data)
        except ValueError:
          self._invalid_code_until = now + INVALID_CODE_S
        else:
          self._code = data
        return

    if now - self._last_scan_time < SCAN_INTERVAL_S:
      return
    self._last_scan_time = now
    gray = scan_image(view.frame, self._rect.width, self._rect.height)
    self._scan_thread = threading.Thread(target=self._scan, args=(gray,), daemon=True)
    self._scan_thread.start()

  def _scan(self, gray: np.ndarray):
    self._scan_result = qrcode.decode(gray)

  def _render(self, rect: rl.Rectangle):
    view = self._camera_view
    if view is None:
      return

    rl.begin_scissor_mode(int(rect.x), int(rect.y), int(rect.width), int(rect.height))
    view._render(rect)
    rl.end_scissor_mode()

    if not view.frame:
      gui_label(rect, tr("camera starting"), font_size=100, font_weight=FontWeight.BOLD, alignment=TextAlignment.CENTER)
    else:
      # around the middle of the picture, where a code held straight in front of the camera shows up
      size = self.GUIDE_SIZE
      guide = rl.Rectangle(rect.x + (rect.width - size) / 2, rect.y + (rect.height - size) / 2, size, size)
      rl.draw_rectangle_rounded_lines_ex(guide, 0.08, 10, 6, rl.Color(255, 255, 255, 200))

      hint_rect = rl.Rectangle(rect.x, rect.y + rect.height - self.HINT_HEIGHT, rect.width, self.HINT_HEIGHT)
      rl.draw_rectangle_rec(hint_rect, rl.Color(0, 0, 0, 160))
      invalid = rl.get_time() < self._invalid_code_until
      hint = tr("This is not an eSIM QR code") if invalid else tr("Hold the eSIM QR code up to the camera")
      gui_label(hint_rect, hint, font_size=60, font_weight=FontWeight.MEDIUM, alignment=TextAlignment.CENTER)

    # drawn last: closing the scanner closes the camera
    self._cancel_button.render(rl.Rectangle(rect.x + 50, rect.y + 50, 400, 120))
    if self._camera_view is None:
      return

    if self._code is not None:
      code, self._code = self._code, None
      self._close()
      self._on_code(code)
    elif self._timed_out:
      self._close()


class EsimInstallingDialog(Widget):
  """Shown while a profile downloads. It has no way out: a download cannot be cancelled."""

  def __init__(self, cellular_manager: CellularManager):
    super().__init__()
    self._cellular_manager = cellular_manager
    self._done = False

  def close(self):
    if gui_app.get_active_widget() is self:
      gui_app.pop_widget()
    else:
      self._done = True  # something was opened on top: leave once that is closed

  def _update_state(self):
    super()._update_state()
    device._reset_interactive_timeout()  # keep the screen on until the download is over
    # the screen below is not drawn while this dialog is up, so the result is picked up here
    self._cellular_manager.process_callbacks()

  def _render(self, rect: rl.Rectangle):
    if self._done:
      gui_app.pop_widget()
      return

    title_rect = rl.Rectangle(rect.x + 100, rect.y, rect.width - 200, rect.height / 2 + 20)
    gui_label(title_rect, tr("Installing eSIM profile..."), font_size=90, font_weight=FontWeight.BOLD,
              alignment=TextAlignment.CENTER, alignment_vertical=TextAlignmentVertical.BOTTOM)
    text_rect = rl.Rectangle(rect.x + 100, rect.y + rect.height / 2 + 60, rect.width - 200, 80)
    gui_label(text_rect, tr("This can take a minute. Keep the device connected to the internet."), font_size=55,
              color=style.ITEM_TEXT_VALUE_COLOR, alignment=TextAlignment.CENTER)


class EsimProfileRow(Widget):
  def __init__(self, profile: Profile, actions_enabled: Callable[[], bool],
               on_switch: Callable[[Profile], None], on_rename: Callable[[Profile], None], on_delete: Callable[[Profile], None]):
    super().__init__()
    self.set_rect(rl.Rectangle(0, 0, 0, style.ITEM_BASE_HEIGHT))
    self.profile = profile
    self.status = ""  # shown in place of the buttons while this profile is being worked on
    self._actions_enabled = actions_enabled
    self._font = gui_app.font(FontWeight.NORMAL)
    self._active_icon = gui_app.texture("icons/checkmark.png", ACTIVE_ICON_SIZE, ACTIVE_ICON_SIZE)

    self._switch_btn = self._button(lambda: tr("SWITCH"), lambda: on_switch(self.profile))
    self._rename_btn = self._button(lambda: tr("RENAME"), lambda: on_rename(self.profile))
    self._delete_btn = self._button(lambda: tr("DELETE"), lambda: on_delete(self.profile))
    self._buttons = (self._switch_btn, self._rename_btn, self._delete_btn)

  @staticmethod
  def _button(text: Callable[[], str], callback: Callable[[], None]) -> Button:
    return Button(text, callback, font_size=BUTTON_FONT_SIZE, font_weight=FontWeight.MEDIUM,
                  button_style=ButtonStyle.LIST_ACTION, border_radius=BUTTON_BORDER_RADIUS, text_padding=0)

  def set_parent_rect(self, parent_rect: rl.Rectangle) -> None:
    super().set_parent_rect(parent_rect)
    self._rect.width = parent_rect.width

  def set_touch_valid_callback(self, touch_callback: Callable[[], bool]) -> None:
    super().set_touch_valid_callback(touch_callback)
    for button in self._buttons:
      button.set_touch_valid_callback(touch_callback)

  def _render(self, rect: rl.Rectangle):
    parent = self._parent_rect
    if parent is not None and (rect.y + rect.height <= parent.y or rect.y >= parent.y + parent.height):
      return

    # three fixed columns from the right edge, where the buttons of other settings are,
    # so that they line up from row to row
    button_y = rect.y + (rect.height - BUTTON_HEIGHT) / 2
    x = rect.x + rect.width
    columns = []
    for _ in self._buttons:
      x -= BUTTON_WIDTH
      columns.append(rl.Rectangle(x, button_y, BUTTON_WIDTH, BUTTON_HEIGHT))
      x -= BUTTON_SPACING
    delete_rect, rename_rect, switch_rect = columns

    name_x = rect.x + style.ITEM_PADDING
    name_rect = rl.Rectangle(name_x, rect.y, switch_rect.x - BUTTON_SPACING - name_x, rect.height)
    gui_label(name_rect, self.profile.display_name, font_size=style.ITEM_TEXT_FONT_SIZE)

    if self.status:
      status_rect = rl.Rectangle(switch_rect.x, rect.y, delete_rect.x + delete_rect.width - switch_rect.x, rect.height)
      gui_label(status_rect, tr(self.status), font_size=BUTTON_FONT_SIZE + 5, color=style.ITEM_TEXT_VALUE_COLOR,
                alignment=TextAlignment.CENTER)
      return

    can_switch, can_rename, can_delete = profile_actions(self.profile)
    enabled = self._actions_enabled()
    if can_switch:
      self._render_button(self._switch_btn, switch_rect, enabled)
    else:
      self._render_active(switch_rect)
    if can_rename:
      self._render_button(self._rename_btn, rename_rect, enabled)
    if can_delete:
      self._render_button(self._delete_btn, delete_rect, enabled)

  @staticmethod
  def _render_button(button: Button, rect: rl.Rectangle, enabled: bool):
    button.set_enabled(enabled)
    button.render(rect)

  def _render_active(self, rect: rl.Rectangle):
    text = tr("ACTIVE")
    font_size = BUTTON_FONT_SIZE + 5
    text_size = measure_text_cached(self._font, text, font_size)
    x = rect.x + (rect.width - ACTIVE_ICON_SIZE - 15 - text_size.x) / 2
    rl.draw_texture_v(self._active_icon, rl.Vector2(x, rect.y + (rect.height - self._active_icon.height) / 2), rl.WHITE)
    rl.draw_text_ex(self._font, text, rl.Vector2(x + ACTIVE_ICON_SIZE + 15, rect.y + (rect.height - text_size.y) / 2),
                    font_size, 0, style.ITEM_TEXT_COLOR)


class EsimLayout(Widget):
  """eSIM profiles of the device: the list, switching, renaming, deleting, and adding one from a QR code.

  Below the profiles are the EID and IMEI, which carriers ask for to issue a profile.
  """

  def __init__(self, back_btn_callback: Callable[[], None], cellular_manager: CellularManager | None = None):
    super().__init__()
    self._cellular_manager = cellular_manager if cellular_manager is not None else CellularManager()
    self._cellular_manager.on_profiles_updated = self._on_profiles_updated
    self._cellular_manager.on_operation_error = self._on_error

    self._back_button = NavButton(tr("Back"))
    self._back_button.set_click_callback(back_btn_callback)
    self._add_button = Button(lambda: tr("Add Profile"), self._add_profile, font_size=60, border_radius=30)
    self._add_button.set_rect(rl.Rectangle(0, 0, ADD_BUTTON_WIDTH, self._back_button.rect.height))
    self._keyboard = Keyboard(max_text_size=NICKNAME_MAX_LENGTH, min_text_size=1)

    self._status_item = text_item(lambda: tr("eSIM"), self._status_text)
    self._status_item.set_visible(lambda: not self._rows)
    self._eid_item = text_item("EID", lambda: self._cellular_manager.eid)
    self._eid_item.set_visible(lambda: bool(self._cellular_manager.eid))
    self._imei_item = text_item("IMEI", self._imei)
    self._imei_item.set_visible(lambda: bool(self._imei()))

    self._rows: dict[str, EsimProfileRow] = {}
    self._scroller = Scroller([], line_separator=True, spacing=0)
    self._installing_dialog: EsimInstallingDialog | None = None
    self._working_on: tuple[str, str] | None = None  # the profile an operation runs on, and what to show for it
    self._rebuild_list()

  def show_event(self):
    super().show_event()
    self._scroller.show_event()
    self._cellular_manager.refresh_profiles()

  def hide_event(self):
    super().hide_event()
    self._scroller.hide_event()

  # ******** state ********

  def _imei(self) -> str:
    return str(self._cellular_manager.modem_state.get("imei") or "")

  def _status_text(self) -> str:
    manager = self._cellular_manager
    return sim_status(manager.is_euicc, manager.poll_failed, str(manager.modem_state.get("iccid") or ""))

  @staticmethod
  def _can_manage() -> bool:
    return ui_state.is_offroad() and not ui_state.prime_state.is_full_prime()

  def _ready(self) -> bool:
    return self._can_manage() and not self._cellular_manager.busy

  def _notice(self) -> str:
    if self._cellular_manager.is_euicc is False:
      return tr("To use eSIM profiles, insert a SIM card that supports them.")
    if ui_state.prime_state.is_full_prime():
      return tr("eSIM profiles cannot be changed while comma prime is active.")
    if not ui_state.is_offroad():
      return tr('Enable "Always Offroad" in Device panel, or turn vehicle off to change.')
    return ""

  @staticmethod
  def _online() -> bool:
    if ui_state.sm["deviceState"].networkType != NetworkType.none:
      return True
    gui_app.push_widget(alert_dialog(tr("Ensure you're connected to the internet and try again.")))
    return False

  def _rebuild_list(self):
    rows: dict[str, EsimProfileRow] = {}
    for profile in sorted_profiles(self._cellular_manager.profiles):
      row = self._rows.get(profile.iccid)
      if row is None:
        row = EsimProfileRow(profile, self._ready, self._switch, self._rename, self._delete)
      row.profile = profile
      rows[profile.iccid] = row
    self._rows = rows

    self._scroller._items.clear()
    for item in (*rows.values(), self._status_item, self._eid_item, self._imei_item):
      self._scroller.add_widget(item)

  def _update_state(self):
    super()._update_state()
    self._cellular_manager.process_callbacks()

    if not self._cellular_manager.busy:
      self._working_on = None
    for iccid, row in self._rows.items():
      row.status = self._working_on[1] if self._working_on is not None and self._working_on[0] == iccid else ""

  # ******** results ********

  def _on_profiles_updated(self):
    added = [p for p in self._cellular_manager.profiles if p.iccid not in self._rows]
    self._rebuild_list()

    dialog, self._installing_dialog = self._installing_dialog, None
    if dialog is not None:
      dialog.close()
      # as on the comma four: a profile that was just installed is the one to use
      if len(added) == 1:
        self._switch(added[0])

  def _on_error(self, error: str):
    cloudlog.error("eSIM error: %s", error)
    self._working_on = None
    dialog, self._installing_dialog = self._installing_dialog, None
    if dialog is not None:
      dialog.close()
    gui_app.push_widget(ConfirmDialog(tr(error), tr("OK"), cancel_text="", rich=True))

  # ******** actions ********

  def _switch(self, profile: Profile):
    if not self._ready():
      return
    self._cellular_manager.switch_profile(profile.iccid)
    self._working_on = (profile.iccid, tr_noop("SWITCHING..."))

  def _delete(self, profile: Profile):
    if not self._ready() or not self._online():
      return

    def confirmed(result: DialogResult):
      if result == DialogResult.CONFIRM and self._ready():
        self._cellular_manager.delete_profile(profile.iccid)
        self._working_on = (profile.iccid, tr_noop("DELETING..."))

    text = tr("Delete the eSIM profile \"{}\"? To use it again you will need a new QR code from your carrier.").format(profile.display_name)
    gui_app.push_widget(ConfirmDialog(text, tr("Delete"), callback=confirmed))

  def _rename(self, profile: Profile):
    if not self._ready():
      return

    def entered(result: DialogResult):
      name = self._keyboard.text.strip()
      if result == DialogResult.CONFIRM and name and self._ready():
        self._cellular_manager.nickname_profile(profile.iccid, name)

    self._ask_name(tr("for \"{}\"").format(profile.display_name), profile.nickname, entered)

  def _add_profile(self):
    if self._ready() and self._online():
      gui_app.push_widget(EsimQrScanner(self._on_code_scanned))

  def _on_code_scanned(self, code: str):
    def entered(result: DialogResult):
      name = self._keyboard.text.strip()
      if result == DialogResult.CONFIRM and name and self._ready():
        self._installing_dialog = EsimInstallingDialog(self._cellular_manager)
        gui_app.push_widget(self._installing_dialog)
        self._cellular_manager.download_profile(code, name)

    self._ask_name(tr("for the new eSIM profile"), "", entered)

  def _ask_name(self, sub_title: str, text: str, callback: Callable[[DialogResult], None]):
    self._keyboard.reset(min_text_size=1)
    self._keyboard.set_title(tr("Enter a name"), sub_title)
    self._keyboard.set_text(text)
    self._keyboard.set_callback(callback)
    gui_app.push_widget(self._keyboard)

  # ******** drawing ********

  def _render(self, rect: rl.Rectangle):
    self._back_button.text = tr("Back")
    self._back_button.set_position(rect.x, rect.y + NAV_TOP)
    self._back_button.render()

    self._add_button.set_enabled(self._ready() and bool(self._cellular_manager.is_euicc))
    self._add_button.set_position(rect.x + rect.width - self._add_button.rect.width, rect.y + NAV_TOP)
    self._add_button.render()

    top = rect.y + NAV_TOP + self._back_button.rect.height + NAV_BOTTOM
    notice = self._notice()
    if notice:
      notice_rect = rl.Rectangle(rect.x + style.ITEM_PADDING, top, rect.width - style.ITEM_PADDING * 2, NOTICE_HEIGHT)
      gui_label(notice_rect, notice, font_size=style.ITEM_DESC_FONT_SIZE, color=style.ITEM_TEXT_VALUE_COLOR)
      top += NOTICE_HEIGHT

    self._scroller.render(rl.Rectangle(rect.x, top, rect.width, rect.y + rect.height - top))
