"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from collections.abc import Callable
from itertools import pairwise

import raylib_nb as rl

from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.sunnypilot.system.fan_curve import DEFAULT_START_TEMP, MIN_SPEED, TEMPS, FanStrength, load_curve, move_point, preset, \
  save_curve, start_index
from openpilot.system.ui.lib.application import FontWeight, MouseEvent, MousePos, TextAlignment, gui_app
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.sunnypilot.lib.styles import style
from openpilot.system.ui.sunnypilot.widgets.list_view import MultipleButtonActionSP
from openpilot.system.ui.widgets import Widget
from openpilot.system.ui.widgets.button import Button
from openpilot.system.ui.widgets.label import gui_label
from openpilot.system.ui.widgets.network import NavButton

CUSTOM = len(FanStrength)  # the button that is lit for a curve that is none of the presets

AXIS_WIDTH = 110
AXIS_HEIGHT = 76
TOP_MARGIN = 60  # room for the value of a point at 100 %
TEMP_MARGIN = 3  # C left of the first point and right of the last one
POINT_RADIUS = 20
GRAB_HEIGHT = 110  # a touch this far above or below a point still takes it

GRID_COLOR = rl.Color(60, 60, 60, 255)
DEFAULT_COLOR = rl.Color(52, 52, 52, 255)
FILL_COLOR = rl.Color(70, 91, 234, 70)
LINE_COLOR = rl.Color(112, 130, 255, 255)
NOW_COLOR = rl.Color(255, 170, 60, 255)


class FanCurveGraph(Widget):
  """The curve with points that can be dragged up and down. A touch only moves a point by as far as the finger moves,
  so touching one, or anything else in the graph, changes nothing."""
  def __init__(self, changed: Callable[[], None]):
    super().__init__()
    self._changed = changed
    self._font = gui_app.font(FontWeight.MEDIUM)
    self.ignition = False
    self.points = preset(False)
    self._drag: tuple[int, float, list[int]] | None = None  # the point, where the touch began, the curve at that time

  def set_curve(self, ignition: bool, points: list[int]) -> None:
    self.ignition = ignition
    self.points = points
    self._drag = None

  @property
  def plot(self) -> rl.Rectangle:
    r = self._rect
    return rl.Rectangle(r.x + AXIS_WIDTH, r.y + TOP_MARGIN, r.width - AXIS_WIDTH, r.height - TOP_MARGIN - AXIS_HEIGHT)

  def position(self, temp: float, speed: float) -> rl.Vector2:
    plot = self.plot
    first, last = TEMPS[0] - TEMP_MARGIN, TEMPS[-1] + TEMP_MARGIN
    x = min(max((temp - first) / (last - first), 0), 1)
    return rl.Vector2(plot.x + x * plot.width, plot.y + (1 - speed / 100) * plot.height)

  def _handle_mouse_press(self, mouse_pos: MousePos) -> None:
    index = min(range(len(TEMPS)), key=lambda i: abs(self.position(TEMPS[i], 0).x - mouse_pos.x))
    if abs(self.position(TEMPS[index], self.points[index]).y - mouse_pos.y) <= GRAB_HEIGHT:
      self._drag = index, mouse_pos.y, self.points

  def _handle_mouse_event(self, mouse_event: MouseEvent) -> None:
    if self._drag is None:
      return
    index, start_y, points = self._drag
    moved = (start_y - mouse_event.pos.y) / self.plot.height * 100
    self.points = move_point(points, index, points[index] + moved, self.ignition)
    if mouse_event.left_released:
      self._drag = None
      if self.points != points:
        self._changed()

  def _outline(self, points: list[int]) -> list[rl.Vector2]:
    """The curve as the fan follows it: while parked there is nothing until it starts, then a step."""
    start = 0 if self.ignition else start_index(points)
    line = [self.position(temp, speed) for temp, speed in zip(TEMPS[start:], points[start:], strict=True)]
    plot = self.plot
    if self.ignition:
      line.insert(0, rl.Vector2(plot.x, line[0].y))
    else:
      line = [rl.Vector2(plot.x, plot.y + plot.height), rl.Vector2(line[0].x, plot.y + plot.height), *line]
    return [*line, rl.Vector2(plot.x + plot.width, line[-1].y)]

  def _fill(self, outline: list[rl.Vector2], color: rl.Color) -> None:
    bottom = self.plot.y + self.plot.height
    for a, b in pairwise(outline):
      if b.x > a.x:
        corners = [a, rl.Vector2(a.x, bottom), rl.Vector2(b.x, bottom), b]
        rl.draw_triangle_fan(corners, len(corners), color)

  def _text(self, text: str, x: float, y: float, size: int, color: rl.Color, align: float = 0.5) -> None:
    text_size = measure_text_cached(self._font, text, size)
    rl.draw_text_ex(self._font, text, rl.Vector2(round(x - text_size.x * align), round(y - text_size.y / 2)), size, 0, color)

  def _render(self, rect: rl.Rectangle) -> None:
    plot = self.plot
    bottom = plot.y + plot.height

    self._fill(self._outline(preset(self.ignition)), DEFAULT_COLOR)
    for speed in range(0, 101, 25):
      y = self.position(0, speed).y
      rl.draw_line_ex(rl.Vector2(plot.x, y), rl.Vector2(plot.x + plot.width, y), 2, GRID_COLOR)
      self._text(f"{speed}%", plot.x - 20, y, 36, style.ITEM_DESC_TEXT_COLOR, align=1)
    for temp in TEMPS:
      x = self.position(temp, 0).x
      rl.draw_line_ex(rl.Vector2(x, plot.y), rl.Vector2(x, bottom), 2, GRID_COLOR)
      self._text(f"{temp}°C", x, bottom + AXIS_HEIGHT - 26, 36, style.ITEM_DESC_TEXT_COLOR)

    outline = self._outline(self.points)
    self._fill(outline, FILL_COLOR)
    for a, b in pairwise(outline):
      rl.draw_line_ex(a, b, 6, LINE_COLOR)

    self._draw_now()

    for i, (temp, speed) in enumerate(zip(TEMPS, self.points, strict=True)):
      point = self.position(temp, speed)
      held = self._drag is not None and self._drag[0] == i
      rl.draw_circle_v(point, POINT_RADIUS * (1.5 if held else 1), LINE_COLOR)
      rl.draw_circle_v(point, POINT_RADIUS * (1.5 if held else 1) - 6, rl.WHITE)
      steep = i + 1 < len(TEMPS) and self.points[i + 1] - speed > 20  # the line goes up through the place above the point
      self._text(f"{speed}%", point.x - (30 if steep else 0), point.y - (62 if held else 46), 48 if held else 34, rl.WHITE)

  def _draw_now(self) -> None:
    """Where the device is now, if this is the curve in use."""
    if not ui_state.sm.seen["deviceState"] or ui_state.ignition != self.ignition:
      return
    temp, speed = now()
    plot = self.plot
    point = self.position(temp, speed)
    rl.draw_line_ex(rl.Vector2(point.x, plot.y), rl.Vector2(point.x, plot.y + plot.height), 4, NOW_COLOR)
    rl.draw_circle_v(point, 12, NOW_COLOR)


def now() -> tuple[float, int]:
  state = ui_state.sm["deviceState"]
  speed = state.fanSpeedPercentDesired
  return state.maxTempC, max(speed, MIN_SPEED) if speed else 0


class FanCurveLayout(Widget):
  def __init__(self, back_btn_callback: Callable[[], None]):
    super().__init__()
    self._back_button = self._child(NavButton(tr("Back")))
    self._back_button.set_click_callback(back_btn_callback)
    self._state = self._child(MultipleButtonActionSP([lambda: tr("Parked"), lambda: tr("Ignition On")], 270, callback=self._on_state))
    self._graph = self._child(FanCurveGraph(self._on_changed))
    self._minus = self._child(Button("-", lambda: self._move_start(-1)))
    self._plus = self._child(Button("+", lambda: self._move_start(1)))
    self._strength = self._child(MultipleButtonActionSP([lambda: tr("Default"), lambda: tr("Strong"), lambda: tr("Maximum"), lambda: tr("Custom")],
                                                        205, callback=self._on_strength))

  @property
  def ignition(self) -> bool:
    return self._state.selected_button == 1

  @property
  def _start(self) -> int:
    return DEFAULT_START_TEMP if self.ignition else TEMPS[start_index(self._graph.points)]

  def show_event(self) -> None:
    super().show_event()
    self._state.selected_button = int(ui_state.ignition)
    self._load()

  def _load(self) -> None:
    self._graph.set_curve(self.ignition, load_curve(ui_state.params, self.ignition))
    self._update_strength()

  def _save(self, points: list[int]) -> None:
    self._graph.set_curve(self.ignition, points)
    save_curve(ui_state.params, self.ignition, points)
    self._update_strength()

  def _update_strength(self) -> None:
    strength = next((s for s in FanStrength if preset(self.ignition, s, self._start) == self._graph.points), None)
    self._strength.selected_button = CUSTOM if strength is None else strength
    self._strength.set_enabled_buttons({*FanStrength, self._strength.selected_button})

  def _on_state(self, _: int) -> None:
    self._load()

  def _on_changed(self) -> None:
    self._save(self._graph.points)

  def _on_strength(self, selected: int) -> None:
    if selected != CUSTOM:
      self._save(preset(self.ignition, FanStrength(selected), self._start))

  def _move_start(self, step: int) -> None:
    points = self._graph.points
    strength = next((s for s in FanStrength if preset(False, s, self._start) == points), None)
    start = start_index(points)
    if strength is not None:
      self._save(preset(False, strength, TEMPS[start + step]))
    elif step < 0:
      self._save(move_point(points, start - 1, MIN_SPEED, False))
    else:
      self._save(move_point(points, start, 0, False))

  def _update_state(self) -> None:
    self._minus.set_enabled(self._start > TEMPS[0])
    self._plus.set_enabled(self._start < DEFAULT_START_TEMP)

  def _render(self, rect: rl.Rectangle) -> None:
    self._back_button.set_position(rect.x, rect.y + 20)
    self._back_button.render()
    self._state.render(rl.Rectangle(rect.x + rect.width - 2 * self._state.button_width, rect.y + 10, 2 * self._state.button_width, style.BUTTON_HEIGHT))
    if ui_state.sm.seen["deviceState"]:
      temp, speed = now()
      gui_label(rl.Rectangle(rect.x + 440, rect.y + 20, 540, 100), tr("Now: {}°C, fan at {}%").format(round(temp), speed), 46, color=NOW_COLOR,
                alignment=TextAlignment.CENTER)

    gui_label(rl.Rectangle(rect.x, rect.y + 145, rect.width, 50), tr("Drag the points up or down. The gray area is the default, and the lowest you can set."),
              38, color=style.ITEM_DESC_TEXT_COLOR)

    controls = rl.Rectangle(rect.x, rect.y + rect.height - style.BUTTON_HEIGHT - 10, rect.width, style.BUTTON_HEIGHT)
    self._graph.render(rl.Rectangle(rect.x, rect.y + 200, rect.width, controls.y - rect.y - 200 - 30))

    strength_width = len(self._strength.buttons) * self._strength.button_width
    self._strength.render(rl.Rectangle(rect.x + rect.width - strength_width, controls.y, strength_width, controls.height))

    left = rl.Rectangle(rect.x, controls.y, rect.width - strength_width - 40, controls.height)
    if self.ignition:
      gui_label(rl.Rectangle(left.x, left.y, left.width, 60), tr("Always runs at 30% or more."), 38, color=style.ITEM_DESC_TEXT_COLOR)
      gui_label(rl.Rectangle(left.x, left.y + 60, left.width, 60), tr("Can exceed the curve when hot."), 38, color=style.ITEM_DESC_TEXT_COLOR)
    else:
      gui_label(rl.Rectangle(left.x, left.y, 240, left.height), tr("Starts at"), 46)
      self._minus.render(rl.Rectangle(left.x + left.width - 440, left.y, 130, left.height))
      gui_label(rl.Rectangle(left.x + left.width - 310, left.y, 180, left.height), f"{self._start}°C", 50, alignment=TextAlignment.CENTER)
      self._plus.render(rl.Rectangle(left.x + left.width - 130, left.y, 130, left.height))
