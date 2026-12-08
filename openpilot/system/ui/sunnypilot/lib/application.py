"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import os
import time

import pyray as rl

try:
  from openpilot.common.params import Params
except (ImportError, OSError):
  Params = None

SHOW_MOUSE_COORDS = os.getenv("SHOW_MOUSE_COORDS") == "1"
SUNNYPILOT_UI = os.getenv("SUNNYPILOT_UI", "1") == "1"
HIGH_FRAME_RATE = 60
FRAME_RATE_COLOR = rl.Color(0, 159, 47, 255)  # the green of raylib's own FPS counter

# A screen that stands still is drawn again this often (seconds), so that what moves on without a
# touch, a clock or a status, is at most this late.
STILL_REDRAW_INTERVAL = 1.0
# Every frame is drawn where each one is wanted (recordings, the UI tests' offscreen run, profiling)
# or when asked for with DRAW_EVERY_FRAME=1.
DRAW_EVERY_FRAME = any(os.getenv(key, "0") not in ("", "0") for key in ("DRAW_EVERY_FRAME", "RECORD", "OFFSCREEN", "PROFILE_RENDER")) \
                   or "BURN_IN" in os.environ
# The driving view gets no frame rate of its own where one rate is asked for (FPS), a recording has
# only one, or frames are drawn as fast as they come (see default_fps).
ONE_FRAME_RATE = "FPS" in os.environ or any(os.getenv(key) == "1" for key in ("RECORD", "OFFSCREEN"))
# raylib's frame rate is an average over the last frames; it is not judged for this long (seconds)
# after frames were left out or the rate was changed.
FRAME_RATE_SETTLE_TIME = 2.0


def _never() -> bool:
  return False


def _no_rate() -> None:
  return None


def retime_filter(first_order_filter, dt: float) -> None:
  """Give a FirstOrderFilter another time step and keep its time constant."""
  rc = first_order_filter.dt * (1 - first_order_filter.alpha) / first_order_filter.alpha
  first_order_filter.dt = dt
  first_order_filter.update_alpha(rc)


def _setting_on(key: str) -> bool:
  """Read an on/off setting while the UI starts. The UI must come up even when it cannot be read."""
  if Params is None:
    return False
  try:
    return Params().get_bool(key)
  except Exception:
    return False


class GuiApplicationExt:
  # frame rate the device runs the UI at when left alone, set by default_fps()
  stock_fps: int = HIGH_FRAME_RATE
  # frame rate of the driving view where it is not the rest of the UI's, set by default_fps()
  _driving_fps: int | None = None

  def __init__(self):
    self._show_mouse_coords = SHOW_MOUSE_COORDS
    self._show_frame_rate = _setting_on("ScreenShowFrameRate")
    self._drawn_at = 0.0             # when a frame was last drawn
    self._drawn_widgets: tuple = ()  # the widgets that frame showed
    self._unsettled_at = 0.0         # when a frame was last left out or the frame rate changed
    self._touched_before = False     # the frame before this one had a touch in it
    self._own_fps: int | None = None  # the rate the frame loop started at, once it has run at another
    self._frame_rate_listeners: list = []

  def _still_frame(self, now: float) -> bool:
    """Whether this frame can be left out, because the screen already shows what it would draw.

    Drawing a frame costs the same whether or not anything moved. A frame is left out only when every
    widget on screen says so of itself, nothing touched the screen in this frame or the one before (a
    widget takes a touch in after it has drawn, so its answer shows a frame later), and the last drawn
    frame is younger than STILL_REDRAW_INTERVAL.

    A widget says so with frame_can_wait(): true when the frame it drew last is the one it would draw
    now. It is asked in every turn of the frame loop in which nothing else forces a frame, and can
    take in there what it otherwise takes in while drawing.
    """
    widgets = tuple(self._nav_stack[-self._nav_stack_widgets_to_render:])
    touched = bool(self._mouse_events)
    still = (not DRAW_EVERY_FRAME and not touched and not self._touched_before
             and bool(widgets) and widgets == self._drawn_widgets
             and now - self._drawn_at < STILL_REDRAW_INTERVAL
             and not (self._show_fps or self._show_frame_rate or self._show_touches)
             and all(getattr(widget, "frame_can_wait", _never)() for widget in widgets))
    self._touched_before = touched
    if still:
      self._unsettled_at = now
    else:
      self._drawn_at = now
      self._drawn_widgets = widgets
    return still

  def _frame_rate_settling(self) -> bool:
    """raylib's frame rate is an average over the last frames it was asked about, so it has to be asked
    about every drawn frame, and holds a wait or the rate before a change for a while after it."""
    return time.monotonic() - self._unsettled_at < FRAME_RATE_SETTLE_TIME

  @classmethod
  def default_fps(cls, stock_fps: int) -> int:
    """Frame rate to run the UI at: the device's own, or 60 when "ScreenHighFrameRate" is on.

    The driving view stays at the device's own rate then (see driving_fps): the camera picture and
    the model's path come in at that rate, so more frames of it cost as many times the work and
    show nothing new.

    This is read once, when the UI starts. Widgets set up their animations for the frame rate
    they are created with, so a change of the setting takes effect the next time the UI starts.
    """
    cls.stock_fps = stock_fps
    cls._driving_fps = None
    if stock_fps < HIGH_FRAME_RATE and _setting_on("ScreenHighFrameRate"):
      if not ONE_FRAME_RATE:
        cls._driving_fps = stock_fps
      return HIGH_FRAME_RATE
    return stock_fps

  @property
  def driving_fps(self) -> int:
    """Frame rate the driving view is drawn at. target_fps is the rate of what is on screen at the
    moment; what counts the driving view's frames from elsewhere takes its rate from here."""
    ui_fps = self._own_fps or self._target_fps
    # only where the frame loop was started at the rate default_fps() gave
    if self._driving_fps and ui_fps == HIGH_FRAME_RATE:
      return self._driving_fps
    return ui_fps

  def built_for_driving(self, build):
    """Build a widget of the driving view: target_fps is the driving view's rate while build() runs,
    for the animations a widget sets up when it is created."""
    fps, self._target_fps = self._target_fps, self.driving_fps
    try:
      return build()
    finally:
      self._target_fps = fps

  def follow_frame_rate(self) -> None:
    """Run the frame loop at the rate the widget on top was built for.

    It says so with frame_rate(); None, or no such method, is the rate the frame loop started at.
    Asked in every turn of the frame loop. A widget that changes its answer while it is drawn calls
    this itself, before anything that reads target_fps.
    """
    top = self._nav_stack[-1] if self._nav_stack else None
    fps = getattr(top, "frame_rate", _no_rate)() or self._own_fps or self._target_fps
    if fps == self._target_fps:
      return
    if self._own_fps is None:
      self._own_fps = self._target_fps
    rl.set_target_fps(fps)
    self._target_fps = fps
    self._unsettled_at = time.monotonic()
    for listener in self._frame_rate_listeners:
      listener(fps)

  def on_frame_rate_change(self, listener) -> None:
    """Call listener(fps) when the frame loop goes over to another rate, for what takes a step in
    every turn of it whatever is on screen."""
    self._frame_rate_listeners.append(listener)

  def set_show_frame_rate(self, show: bool):
    self._show_frame_rate = show

  def _draw_frame_rate(self, font):
    """Draw the current frame rate in the top left corner (the "Show Frame Rate" setting)."""
    rl.draw_text_ex(font, f"{rl.get_fps()} FPS", rl.Vector2(12, 0), 30, 0, FRAME_RATE_COLOR)

  @classmethod
  def high_frame_rate_available(cls) -> bool:
    """Whether the device normally runs below 60 FPS, i.e. the setting changes anything."""
    return cls.stock_fps < HIGH_FRAME_RATE

  @staticmethod
  def sunnypilot_ui() -> bool:
    return SUNNYPILOT_UI

  def _draw_mouse_coordinates(self, font):
    coords_text = f"X:{int(rl.get_mouse_x())}, Y:{int(rl.get_mouse_y())}"

    green_color = rl.Color(0, 159, 47, 255)  # Match the green color of FPS counter

    # Calculate text width to position it at the right edge; estimate width based on text length
    # Each character is approximately 10-12 pixels wide at font size 20
    estimated_text_width = len(coords_text) * 11

    # Position text at the top right corner, 10px from the top
    screen_width = self._scaled_width if self._scale != 1.0 else self._width
    text_pos = rl.Vector2(screen_width - estimated_text_width - 10, 6)

    # Draw the text
    rl.draw_text_ex(font, coords_text, text_pos, 20, 0, green_color)

  def set_show_mouse_coords(self, show: bool):
    self._show_mouse_coords = show
