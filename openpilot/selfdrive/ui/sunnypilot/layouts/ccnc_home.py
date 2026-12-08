"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import datetime
import time
from collections.abc import Callable
from importlib.resources import as_file
from typing import Union

import pyray as rl

import openpilot.selfdrive.ui.layouts.settings.settings as OP
from openpilot.cereal import log
from openpilot.common.constants import CV
from openpilot.common.time_helpers import system_time_valid
from openpilot.selfdrive.ui.layouts.home import REFRESH_INTERVAL, HomeLayoutState
from openpilot.selfdrive.ui.sunnypilot.layouts.home import HomeLayoutSP
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.selfdrive.ui.widgets.pairing_dialog import PairingDialog
from openpilot.system.ui.lib.application import FONT_DIR, FONT_SCALE, FontWeight, MouseEvent, MousePos, gui_app
from openpilot.system.ui.lib.multilang import multilang, tr, trn
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.widgets import Widget
from openpilot.system.ui.widgets.confirm_dialog import alert_dialog

# The home screen of Hyundai's ccNC head unit, rebuilt for the comma 3X. Colours and proportions were measured
# on the home screen picture of the ccNC manual (ownersmanual.hyundai.com/ivi/ccNC): widgets of an upper part
# and a darker strip with the title, widths 3 : 2 : 1, round buttons with a thin ring, short dashes as page
# marks. The 3X is about half as large as the car's screen, so text and buttons are larger than there.
TOP_HEIGHT = 150
BOTTOM_HEIGHT = 84
MARGIN = 50
GAP = 20
RADIUS = 16
STRIP_HEIGHT = 290
RING_SIZE = 132
SWIPE_START = 30    # px a touch has to move sideways before it turns the page instead of tapping
PAGES = 2


def _c(value: int, alpha: int = 255) -> rl.Color:
  return rl.Color(value >> 16 & 0xFF, value >> 8 & 0xFF, value & 0xFF, alpha)


class Palette:
  WIDGET = _c(0x13181E)
  STRIP = _c(0x0D1218)
  TILE = _c(0x121920)
  TEXT = _c(0xE4E5E4)
  TEXT_2 = _c(0xCBCFD3)
  TEXT_3 = _c(0x7C838B)
  ICON = _c(0xA4A8AD)
  RING = _c(0x957F74)
  RING_FILL = _c(0x10161D)
  RING_PRESSED = _c(0x232C37)
  TEAL = _c(0x86B8B9)
  BLUE = _c(0x19B8ED)
  BLUE_TEXT = _c(0x06202C)
  GOOD = _c(0x5FD0A0)
  LINE = _c(0xFFFFFF, 26)
  PAGE_MARK = _c(0x4A5057)
  # the pastel outline colours of the ccNC settings tiles
  ACCENTS = (_c(0x8FC3C3), _c(0xB3A6D6), _c(0xC9B693), _c(0x9DD0FF), _c(0x94A6B8), _c(0xD6A6B3))


# Where the device cannot tell: it keeps UTC and has no time zone setting. The country of the downloaded OSM
# map says where the car drives, the language is the next best guess. Countries with one time zone only.
COUNTRY_ZONES = {
  "KR": "Asia/Seoul", "JP": "Asia/Tokyo", "TW": "Asia/Taipei", "TH": "Asia/Bangkok", "DE": "Europe/Berlin",
  "FR": "Europe/Paris", "GB": "Europe/London", "NL": "Europe/Amsterdam", "IT": "Europe/Rome", "PL": "Europe/Warsaw",
}
LANGUAGE_ZONES = {"ko": "Asia/Seoul", "ja": "Asia/Tokyo", "th": "Asia/Bangkok"}


def local_time(country: str | None, language: str) -> datetime.datetime | None:
  """The time to show, None when the clock is not set yet or the time zone cannot be told."""
  if not system_time_valid():
    return None
  if time.localtime().tm_gmtoff != 0:
    return datetime.datetime.now()
  zone = COUNTRY_ZONES.get(country or "") or LANGUAGE_ZONES.get(language)
  if zone is None:
    return None
  try:
    from zoneinfo import ZoneInfo
    return datetime.datetime.now(ZoneInfo(zone))
  except Exception:
    return None


def car_name() -> str:
  bundle = ui_state.params.get("CarPlatformBundle")
  if bundle and bundle.get("name"):
    return str(bundle["name"])
  CP = ui_state.CP
  if CP is None or CP.carFingerprint in ("", "MOCK"):
    return "sunnypilot"
  parts = CP.carFingerprint.split("_")
  return " ".join(parts[1:] if len(parts) > 1 else parts)


def _rgb(color) -> tuple:
  """A status colour is an rl.Color in some places and a plain tuple in others."""
  try:
    return (color.r, color.g, color.b)
  except AttributeError:
    return tuple(color[:3])


def _is_white(color) -> bool:
  return _rgb(color) == (255, 255, 255)


def _text(text: str, x: float, y: float, px: float, color: rl.Color, weight: FontWeight = FontWeight.MEDIUM, align: int = 0) -> float:
  """Draw text px high at x (align 0: its left edge, 1: its middle, 2: its right edge). Returns its width."""
  font = gui_app.font(weight)
  size = px / FONT_SCALE
  width = measure_text_cached(font, text, size).x
  if align == 1:
    x -= width / 2
  elif align == 2:
    x -= width
  rl.draw_text_ex(font, text, rl.Vector2(round(x), round(y)), size, 0, color)
  return width


def _rounded(x: float, y: float, w: float, h: float, r: float, color: rl.Color):
  rl.draw_rectangle_rounded(rl.Rectangle(x, y, w, h), min(1.0, 2 * r / min(w, h)), 24, color)


def _polyline(points: list[tuple[float, float]], thick: float, color: rl.Color):
  for a, b in zip(points, points[1:], strict=False):
    rl.draw_line_ex(rl.Vector2(*a), rl.Vector2(*b), thick, color)
  for p in points:
    rl.draw_circle_v(rl.Vector2(*p), thick / 2, color)


def _arc(cx: float, cy: float, r: float, thick: float, a0: float, a1: float, color: rl.Color):
  rl.draw_ring(rl.Vector2(cx, cy), r - thick / 2, r + thick / 2, a0, a1, 64, color)


def _icon_download(cx: float, cy: float):
  _polyline([(cx, cy - 26), (cx, cy + 10)], 7, Palette.ICON)
  _polyline([(cx - 17, cy - 6), (cx, cy + 12), (cx + 17, cy - 6)], 7, Palette.ICON)
  _polyline([(cx - 24, cy + 28), (cx + 24, cy + 28)], 7, Palette.ICON)


def _icon_list(cx: float, cy: float):
  for dy in (-18, 0, 18):
    rl.draw_circle_v(rl.Vector2(cx - 24, cy + dy), 4, Palette.ICON)
    _polyline([(cx - 10, cy + dy), (cx + 26, cy + dy)], 6, Palette.ICON)


def _icon_state(cx: float, cy: float, r: float, thick: float, ok: bool):
  """A ring with a check mark in it, or with a dash when things are not in order."""
  color = Palette.TEAL if ok else Palette.TEXT_3
  _arc(cx, cy, r, thick, 0, 360, color)
  if ok:
    _polyline([(cx - r * 0.45, cy), (cx - r * 0.1, cy + r * 0.38), (cx + r * 0.5, cy - r * 0.34)], thick, color)
  else:
    _polyline([(cx - r * 0.4, cy), (cx + r * 0.4, cy)], thick, color)


def _icon_bell(cx: float, cy: float, s: float, color: rl.Color, thick: float):
  r = s * 0.30
  _arc(cx, cy - s * 0.08, r, thick, 180, 360, color)
  for sgn in (-1, 1):
    _polyline([(cx + sgn * r, cy - s * 0.08), (cx + sgn * r, cy + s * 0.16), (cx + sgn * s * 0.42, cy + s * 0.30)], thick, color)
  _polyline([(cx - s * 0.42, cy + s * 0.30), (cx + s * 0.42, cy + s * 0.30)], thick, color)
  _arc(cx, cy + s * 0.36, s * 0.09, thick, 0, 180, color)
  _polyline([(cx, cy - s * 0.38), (cx, cy - s * 0.46)], thick, color)


def _icon_wifi(cx: float, cy: float, strength: int):
  """Three arcs over a dot; strength 0..5 as the sidebar counts it."""
  lit = 0 if strength <= 0 else 1 if strength <= 2 else 2 if strength <= 3 else 3
  for i, r in enumerate((18, 33, 48)):
    _arc(cx, cy, r, 6, 225, 315, Palette.TEXT_2 if i < lit else Palette.PAGE_MARK)
  rl.draw_circle_v(rl.Vector2(cx, cy), 6, Palette.TEXT_2 if strength > 0 else Palette.PAGE_MARK)


class CcncHomeLayout(HomeLayoutSP):
  HIDES_SIDEBAR = True  # the status the sidebar shows is in this screen's top row

  def __init__(self):
    super().__init__()
    self._open_settings: Callable[[int], None] | None = None
    self._sidebar = None

    self._gear = gui_app.texture("icons/settings.png", 62, 62)
    self._digits_font: rl.Font | None = None

    self._page = 0
    self._page_pos = 0.0          # 0: the widgets, 1: the tiles; in between while the page turns
    self._press_x: float | None = None
    self._drag = 0.0
    self._swiping = False         # a touch is moving the page right now
    self._swiped = False          # the touch that is down, or was just lifted, moved the page: it is no tap
    self._hits: list[tuple[rl.Rectangle, Callable[[], None]]] = []
    self._at_rest = False         # the last frame drew the home page standing still
    self._status_drawn: tuple = ()  # the status that frame showed, see _status_shown()

    self._stats: dict = {}
    self._car_name = "sunnypilot"
    self._car_name_of = None      # the CarParams the name was last taken from
    self._version: list[str] = []
    self._osm_country: str | None = None

  # ---- wiring ----

  def set_ccnc_callbacks(self, open_settings: Callable[[int], None], sidebar: Widget):
    self._open_settings = open_settings
    self._sidebar = sidebar

  def _refresh(self):
    super()._refresh()
    self._stats = self.params.get("ApiCache_DriveStats") or {}
    self._car_name = car_name()
    # "version / branch / commit / date"
    self._version = [part.strip() for part in (self.params.get("UpdaterCurrentDescription") or "").split(" / ") if part.strip()]
    self._osm_country = self.params.get("OsmLocationName") if self.params.get_bool("OsmLocal") else None

  def _settings(self, panel: str):
    # by name: the sunnypilot settings replace OP.PanelType with a longer one when they are imported
    if self._open_settings:
      self._open_settings(OP.PanelType[panel])

  def _show_pairing(self):
    if not system_time_valid():
      gui_app.push_widget(alert_dialog(tr("Please connect to Wi-Fi to complete initial pairing")))
      return
    gui_app.push_widget(PairingDialog())

  # ---- state ----

  def show_event(self):
    super().show_event()
    self._at_rest = False  # another screen's picture is up

  def frame_can_wait(self) -> bool:
    """Whether the screen already shows this page as it is (GuiApplicationExt._still_frame).

    Nothing here moves by itself but the turning page. A touch is drawn at once, and so is a status
    that changed. The clock and the figures move on with the frame that is drawn every second anyway.
    """
    if not self._at_rest or self.current_state != HomeLayoutState.HOME:
      return False
    # This is asked in every turn of the frame loop that draws nothing. The sidebar takes its status
    # from the message of the very turn it is asked in, so it has to be asked in each of them too.
    if self._sidebar is not None:
      self._sidebar._update_state()
    return self._status_shown() == self._status_drawn

  def _status_shown(self) -> tuple:
    """What the status in the top row and in the first widget reads right now."""
    sb = self._sidebar
    if sb is None:
      return (ui_state.panda_type,)
    statuses = (sb._temp_status, sb._connect_status, sb._sunnylink_status)
    return (ui_state.panda_type, sb._net_type, sb._net_strength, *((s.label, s.value, _rgb(s.color)) for s in statuses))

  def _update_state(self):
    r = self._rect
    self.content_rect = rl.Rectangle(r.x + MARGIN, r.y + TOP_HEIGHT, r.width - 2 * MARGIN, r.height - TOP_HEIGHT - MARGIN)
    if self._sidebar is not None:
      self._sidebar._update_state()  # it is not drawn while this screen shows, so nothing else keeps it current
    if ui_state.CP is not self._car_name_of:  # read again every few seconds, and not yet when the UI starts
      self._car_name_of = ui_state.CP
      self._car_name = car_name()

    target = float(self._page)
    if self._swiping and r.width > 0:
      target = min(PAGES - 1.0, max(0.0, self._page - self._drag / r.width))
      self._page_pos = target
    else:
      step = min(1.0, rl.get_frame_time() * 12)
      self._page_pos += (target - self._page_pos) * step
      if abs(target - self._page_pos) < 0.002:
        self._page_pos = target

  # ---- touch ----

  def _handle_mouse_press(self, mouse_pos: MousePos):
    self._press_x = mouse_pos.x
    self._drag = 0.0
    self._swiping = False
    self._swiped = False

  def _handle_mouse_event(self, mouse_event: MouseEvent):
    if self._press_x is None or self.current_state != HomeLayoutState.HOME:
      return
    self._drag = mouse_event.pos.x - self._press_x
    if abs(self._drag) > SWIPE_START:
      self._swiping = True
      self._swiped = True
    if mouse_event.left_released:
      if self._swiping and abs(self._drag) > self._rect.width * 0.15:
        self._page = min(PAGES - 1, max(0, self._page + (1 if self._drag < 0 else -1)))
      self._swiping = False
      self._press_x = None

  def _handle_mouse_release(self, mouse_pos: MousePos):
    Widget._handle_mouse_release(self, mouse_pos)
    if self._swiped or self.current_state != HomeLayoutState.HOME:
      return
    for rect, action in reversed(self._hits):
      if rl.check_collision_point_rec(mouse_pos, rect):
        action()
        return

  def _pressed_in(self, rect: rl.Rectangle) -> bool:
    return self.is_pressed and not self._swiped and rl.check_collision_point_rec(gui_app.last_mouse_event.pos, rect)

  # ---- drawing ----

  def _render(self, rect: rl.Rectangle):
    now = time.monotonic()
    if now - self.last_refresh >= REFRESH_INTERVAL:
      self._refresh()
      self.last_refresh = now

    self._hits = []
    self._at_rest = False
    self._draw_background(rect)
    self._draw_top_row(rect)

    if self.current_state == HomeLayoutState.UPDATE:
      self._render_update_view()
      return
    if self.current_state == HomeLayoutState.ALERTS:
      self._render_alerts_view()
      return

    if self._page_pos < 0.999:
      self._draw_widgets(rect, -self._page_pos * rect.width)
    if self._page_pos > 0.001:
      self._draw_tiles(rect, (1.0 - self._page_pos) * rect.width)
    self._draw_page_marks(rect)
    self._at_rest = not self._swiping and self._page_pos == float(self._page)
    self._status_drawn = self._status_shown()

  def _draw_background(self, rect: rl.Rectangle):
    rl.draw_rectangle_rec(rect, rl.BLACK)
    # the dark, smoke-like blue of the car's screen behind the widgets
    w = rect.width
    rl.draw_circle_gradient(rl.Vector2(rect.x + w * 0.46, rect.y - 160), 1000, _c(0x15283A, 150), _c(0, 0))
    rl.draw_circle_gradient(rl.Vector2(rect.x + w * 0.67, rect.y + 240), 620, _c(0x10202E, 90), _c(0, 0))
    rl.draw_circle_gradient(rl.Vector2(rect.x + w * 0.19, rect.y + rect.height + 80), 760, _c(0x0C1722, 110), _c(0, 0))

  def _digits(self, text: str, x: float, y: float, px: float, color: rl.Color, align: int = 0) -> float:
    """Text in the thin figures of the car's clock. Only figures and a few signs are in this font."""
    if self._digits_font is None:
      codepoints = [ord(ch) for ch in "0123456789:.,- "]
      buffer = rl.ffi.new("int[]", codepoints)
      with as_file(FONT_DIR) as fspath:
        self._digits_font = rl.load_font_ex((fspath / "Inter-Light.ttf").as_posix(), 200, rl.ffi.cast("int *", buffer), len(codepoints))
      rl.gen_texture_mipmaps(self._digits_font.texture)
      rl.set_texture_filter(self._digits_font.texture, rl.TextureFilter.TEXTURE_FILTER_TRILINEAR)
    width = rl.measure_text_ex(self._digits_font, text, px, 0).x  # noqa: TID251
    if align == 1:
      x -= width / 2
    elif align == 2:
      x -= width
    draw = getattr(rl, "_orig_draw_text_ex", rl.draw_text_ex)  # past the size and language handling of the UI's text
    draw(self._digits_font, text, rl.Vector2(round(x), round(y)), px, 0, color)
    return width

  def _draw_top_row(self, rect: rl.Rectangle):
    x0, y0 = rect.x, rect.y
    menu = rl.Rectangle(x0 + 30, y0 + 20, 110, 112)
    color = Palette.TEXT_3 if self._pressed_in(menu) else _c(0xC6CACE)
    for dy in (-17, 0, 17):
      _polyline([(x0 + 62, y0 + 76 + dy), (x0 + 104, y0 + 76 + dy)], 5, color)
    name_width = _text(self._car_name, x0 + 134, y0 + 42, 60, Palette.TEXT)
    self._hits.append((rl.Rectangle(menu.x, menu.y, 104 + name_width + 20, menu.height), lambda: self._settings("DEVICE")))

    x = x0 + rect.width - MARGIN
    now = local_time(self._osm_country, multilang.language)
    if now is not None:
      x -= _text("PM" if now.hour >= 12 else "AM", x, y0 + 70, 40, Palette.TEXT, FontWeight.NORMAL, align=2) + 14
      x -= self._digits(f"{now.hour % 12 or 12}:{now.minute:02d}", x, y0 + 30, 86, Palette.TEXT, align=2) + 60

    sb = self._sidebar
    if sb is None:
      return
    for label, status in ((tr(sb._sunnylink_status.label), sb._sunnylink_status), (sb._connect_status.label, sb._connect_status)):
      x -= _text(label, x, y0 + 52, 34, Palette.TEXT_2, align=2)
      rl.draw_circle_v(rl.Vector2(x - 22, y0 + 76), 8, Palette.GOOD if _is_white(status.color) else status.color)
      x -= 22 + 8 + 44
    if sb._net_type == "Wi-Fi":
      _icon_wifi(x - 30, y0 + 100, sb._net_strength)
    else:
      _text(tr(sb._net_type), x, y0 + 52, 34, Palette.TEXT_2 if sb._net_strength > 0 else Palette.TEXT_3, align=2)

  # -- first page: three widgets, as wide as the map, the media and the phone widget of the car --

  def _widget(self, x: float, y: float, w: float, h: float) -> float:
    """The two-tone body of a widget. Returns the height of its upper part."""
    upper = h - STRIP_HEIGHT
    _rounded(x, y, w, h, RADIUS, Palette.STRIP)
    _rounded(x, y, w, upper, RADIUS, Palette.WIDGET)
    rl.draw_rectangle(int(x), int(y + upper - RADIUS), int(w), RADIUS, Palette.WIDGET)
    return upper

  def _strip(self, x: float, y: float, title: str, line: str, max_width: float):
    _text(title, x + 36, y + 34, 56, Palette.TEXT)
    font = gui_app.font(FontWeight.MEDIUM)
    full = line
    while len(line) > 1 and measure_text_cached(font, line + ("" if line == full else "..."), 46 / FONT_SCALE).x > max_width:
      line = line[:-1].rstrip()
    _text(line if line == full else line + "...", x + 36, y + 162, 46, Palette.TEXT_2)

  def _ring(self, cx: float, cy: float, icon: Callable[[float, float], None], action: Callable[[], None], dot: bool = False):
    hit = rl.Rectangle(cx - RING_SIZE / 2, cy - RING_SIZE / 2, RING_SIZE, RING_SIZE)
    rl.draw_circle_v(rl.Vector2(cx, cy), RING_SIZE / 2, Palette.RING_PRESSED if self._pressed_in(hit) else Palette.RING_FILL)
    rl.draw_ring(rl.Vector2(cx, cy), RING_SIZE / 2 - 3, RING_SIZE / 2, 0, 360, 96, Palette.RING)
    icon(cx, cy)
    if dot:
      rl.draw_circle_v(rl.Vector2(cx + RING_SIZE * 0.34, cy - RING_SIZE * 0.34), 13, Palette.BLUE)
    self._hits.append((hit, action))

  def _icon_gear(self, cx: float, cy: float):
    rl.draw_texture_ex(self._gear, rl.Vector2(cx - self._gear.width / 2, cy - self._gear.height / 2), 0.0, 1.0, Palette.ICON)

  def _draw_widgets(self, rect: rl.Rectangle, dx: float):
    top = rect.y + TOP_HEIGHT
    h = rect.height - TOP_HEIGHT - BOTTOM_HEIGHT
    unit = (rect.width - 2 * MARGIN - 5 * GAP) / 6
    w1, w2, w3 = 3 * unit + 2 * GAP, 2 * unit + GAP, unit
    x1 = rect.x + MARGIN + dx
    x2 = x1 + w1 + GAP
    x3 = x2 + w2 + GAP
    ring_y = top + h - STRIP_HEIGHT + 190
    panda_connected = ui_state.panda_type != log.PandaState.PandaType.unknown

    # 1: sunnypilot, where the car has its map
    upper = self._widget(x1, top, w1, h)
    self._draw_status(x1, top, w1, upper, panda_connected)
    self._strip(x1, top + upper, "sunnypilot", " · ".join(self._version[:2]), w1 - 36 - 2 * RING_SIZE - 30 - 34 - 30)
    self._ring(x1 + w1 - 34 - RING_SIZE / 2, ring_y, self._icon_gear, lambda: self._settings("DEVICE"))
    self._ring(x1 + w1 - 34 - RING_SIZE - 30 - RING_SIZE / 2, ring_y, _icon_download, self._on_update, dot=self.update_available)

    # 2: drives, where the car has its media widget
    upper = self._widget(x2, top, w2, h)
    rl.begin_scissor_mode(int(x2), int(top), int(w2), int(upper))
    rl.draw_circle_gradient(rl.Vector2(x2 + 120, top + upper), 520, _c(0x1F3A44, 120), _c(0x13181E, 0))
    rl.end_scissor_mode()
    week, total = self._stats.get("week", {}), self._stats.get("all", {})
    _text(tr("PAST WEEK"), x2 + 44, top + 48, 44, Palette.TEXT_2)
    number_width = self._digits(self._distance(week), x2 + 36, top + 150, 240, Palette.TEXT)
    _text(self._distance_unit(), x2 + 36 + number_width + 18, top + 300, 64, Palette.TEXT_2, FontWeight.NORMAL)
    drives, hours = int(week.get("routes", 0)), int(week.get("minutes", 0) / 60)
    drives_width = _text(trn("{} drive", "{} drives", drives).format(drives), x2 + 44, top + upper - 104, 50, Palette.TEXT, FontWeight.BOLD)
    _text("/ " + trn("{} hour", "{} hours", hours).format(hours), x2 + 44 + drives_width + 16, top + upper - 104, 50, Palette.TEXT_3)
    self._strip(x2, top + upper, tr("Trips"), f"{tr('ALL TIME')} {self._distance(total)} {self._distance_unit()}", w2 - 36 - RING_SIZE - 34 - 30)
    self._hits.append((rl.Rectangle(x2, top, w2, h), lambda: self._settings("TRIPS")))
    self._ring(x2 + w2 - 34 - RING_SIZE / 2, ring_y, _icon_list, lambda: self._settings("TRIPS"))

    # 3: notices, where the car has its phone widget
    upper = self._widget(x3, top, w3, h)
    notices = self.alert_count + (1 if self.update_available else 0)
    _icon_bell(x3 + w3 / 2, top + upper / 2 - 6, 190, Palette.TEAL if notices else Palette.TEXT_3, 7)
    if notices:
      rl.draw_circle_v(rl.Vector2(x3 + w3 / 2 + 62, top + upper / 2 - 84), 30, Palette.BLUE)
      _text(str(notices), x3 + w3 / 2 + 62, top + upper / 2 - 108, 44, Palette.BLUE_TEXT, align=1)
    if self.alert_count:
      line = trn("{} ALERT", "{} ALERTS", self.alert_count).format(self.alert_count)
    else:
      line = tr("UPDATE") if self.update_available else tr("None")
    self._strip(x3, top + upper, tr("Alerts"), line, w3 - 72)
    self._hits.append((rl.Rectangle(x3, top, w3, h), self._on_notices))

  def _distance(self, stats: dict) -> str:
    miles = stats.get("distance", 0)
    return f"{int(miles * CV.MPH_TO_KPH if ui_state.is_metric else miles):,}"

  @staticmethod
  def _distance_unit() -> str:
    return "km" if ui_state.is_metric else "mi"

  def _on_update(self):
    if self.update_available:
      self._set_state(HomeLayoutState.UPDATE)
    else:
      self._settings("SOFTWARE")

  def _on_notices(self):
    if self.alert_count:
      self._set_state(HomeLayoutState.ALERTS)
    elif self.update_available:
      self._set_state(HomeLayoutState.UPDATE)

  def _draw_status(self, x: float, y: float, w: float, upper: float, panda_connected: bool):
    """The first widget: whether the car can be driven with sunnypilot as things stand, and how the device is."""
    rl.begin_scissor_mode(int(x), int(y), int(w), int(upper))
    rl.draw_circle_gradient(rl.Vector2(x + 150, y + 150), 560, _c(0x1A4A5C, 110), _c(0x13181E, 0))
    rl.end_scissor_mode()
    # the glow was painted over the widget's rounded upper left corner: give that back to the background
    rl.begin_scissor_mode(int(x), int(y), RADIUS, RADIUS)
    rl.draw_ring(rl.Vector2(x + RADIUS, y + RADIUS), RADIUS, RADIUS * 1.6, 180, 270, 16, _c(0x04080C))
    rl.end_scissor_mode()

    # an offroad alert may be one that keeps sunnypilot from starting, so "ready" is said only without any
    ready = panda_connected and not self.alert_count
    if ready:
      headline, line = tr("Ready to drive"), tr("Vehicle connected")
    elif panda_connected:
      headline, line = tr("Vehicle connected"), trn("{} ALERT", "{} ALERTS", self.alert_count).format(self.alert_count)
    else:
      headline, line = tr("Vehicle not connected"), ""
    _icon_state(x + 132, y + 168, 76, 7, ready)
    _text(headline, x + 250, y + (96 if line else 122), 76, Palette.TEXT)
    if line:
      _text(line, x + 252, y + 196, 46, Palette.TEXT_2)

    columns = self._device_figures()
    column_width = (w - 72) / len(columns)
    ty = y + upper - 210
    for i, (label, value, dot) in enumerate(columns):
      cx = x + 36 + i * column_width
      if i:
        rl.draw_line_ex(rl.Vector2(cx, ty), rl.Vector2(cx, ty + 160), 2, Palette.LINE)
      tx = cx + (30 if i else 8)
      _text(label, tx, ty + 6, 40, Palette.TEXT_3)
      if dot is not None:
        rl.draw_circle_v(rl.Vector2(tx + 12, ty + 116), 11, dot)
        tx += 40
      _text(value, tx, ty + 76, 64, Palette.TEXT, FontWeight.BOLD)

  def _device_figures(self) -> list[tuple[str, str, Union[rl.Color, None]]]:  # rl.Color is a function, which "|" does not take
    """Temperature, free storage and network: what the sidebar shows, and the storage it leaves out."""
    device_state = ui_state.sm["deviceState"]
    sb = self._sidebar
    temperature = ("", None) if sb is None else (tr(sb._temp_status.value), Palette.GOOD if _is_white(sb._temp_status.color) else sb._temp_status.color)
    return [
      (tr("TEMP"), temperature[0], temperature[1]),
      (tr("Storage"), f"{round(device_state.freeSpacePercent)}%", None),
      (tr("Network"), "" if sb is None else tr(sb._net_type), None),
    ]

  # -- second page: tiles as on the car's settings screen --

  def _draw_tiles(self, rect: rl.Rectangle, dx: float):
    prime = ui_state.prime_state
    if not prime.is_paired():
      prime_text, prime_action = tr("Pair device"), self._show_pairing
    else:
      prime_text, prime_action = tr("✓ SUBSCRIBED") if prime.is_prime() else tr("Paired"), None
    temperature, storage, network = self._device_figures()
    tiles: list[tuple[str, str, Callable[[], None] | None]] = [
      (tr("Firehose Mode"), "", lambda: self._settings("FIREHOSE")),
      (tr("comma prime"), prime_text, prime_action),
      (tr("Software"), tr("UPDATE") if self.update_available else "".join(self._version[:1]), self._on_update),
      (temperature[0], temperature[1], None),
      (storage[0], storage[1], None),
      (network[0], network[1], lambda: self._settings("NETWORK")),
    ]

    columns = 3
    top = rect.y + TOP_HEIGHT
    h = rect.height - TOP_HEIGHT - BOTTOM_HEIGHT
    tile_w = (rect.width - 2 * MARGIN - (columns - 1) * GAP) / columns
    rows = (len(tiles) + columns - 1) // columns
    tile_h = (h - (rows - 1) * GAP) / rows
    for i, (title, value, action) in enumerate(tiles):
      x = rect.x + MARGIN + dx + (i % columns) * (tile_w + GAP)
      y = top + (i // columns) * (tile_h + GAP)
      hit = rl.Rectangle(x, y, tile_w, tile_h)
      _rounded(x, y, tile_w, tile_h, RADIUS, Palette.RING_PRESSED if action and self._pressed_in(hit) else Palette.TILE)
      _text(title, x + 40, y + 36, 56, Palette.TEXT)
      accent = Palette.ACCENTS[i % len(Palette.ACCENTS)]
      if value:
        _text(value, x + tile_w - 40, y + tile_h - 110, 64, accent, align=2)
      elif action:  # nothing to tell, but it opens something
        cx, cy = x + tile_w - 62, y + tile_h - 78
        _polyline([(cx - 16, cy - 30), (cx + 14, cy), (cx - 16, cy + 30)], 6, accent)
      if action:
        self._hits.append((hit, action))

  def _draw_page_marks(self, rect: rl.Rectangle):
    y = rect.y + rect.height - BOTTOM_HEIGHT + 40
    x = rect.x + rect.width / 2 - (PAGES * 56 - 8) / 2
    for i in range(PAGES):
      _rounded(x + i * 56, y, 48, 7, 3.5, Palette.TEXT if i == round(self._page_pos) else Palette.PAGE_MARK)
    self._hits.append((rl.Rectangle(x - 40, y - 40, PAGES * 56 + 72, 84), self._next_page))

  def _next_page(self):
    self._page = (self._page + 1) % PAGES
