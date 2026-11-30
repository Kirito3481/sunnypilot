"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import os

import pyray as rl

try:
  from openpilot.common.params import Params
except (ImportError, OSError):
  Params = None

SHOW_MOUSE_COORDS = os.getenv("SHOW_MOUSE_COORDS") == "1"
SUNNYPILOT_UI = os.getenv("SUNNYPILOT_UI", "1") == "1"
HIGH_FRAME_RATE = 60
FRAME_RATE_COLOR = rl.Color(0, 159, 47, 255)  # the green of raylib's own FPS counter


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

  def __init__(self):
    self._show_mouse_coords = SHOW_MOUSE_COORDS
    self._show_frame_rate = _setting_on("ScreenShowFrameRate")

  @classmethod
  def default_fps(cls, stock_fps: int) -> int:
    """Frame rate to run the UI at: the device's own, or 60 when "ScreenHighFrameRate" is on.

    This is read once, when the UI starts. Widgets set up their animations for the frame rate
    they are created with, so a change of the setting takes effect the next time the UI starts.
    """
    cls.stock_fps = stock_fps
    if stock_fps < HIGH_FRAME_RATE and _setting_on("ScreenHighFrameRate"):
      return HIGH_FRAME_RATE
    return stock_fps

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
