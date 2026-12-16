"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import os

import raylib_nb as rl

SHOW_MOUSE_COORDS = os.getenv("SHOW_MOUSE_COORDS") == "1"
SUNNYPILOT_UI = os.getenv("SUNNYPILOT_UI", "1") == "1"
SMOOTH_FPS = 60
# a recording has one frame rate, and an offscreen run draws as fast as it can
FIXED_FPS = any(os.getenv(key) == "1" for key in ("RECORD", "OFFSCREEN"))


def retime_filter(first_order_filter, dt: float) -> None:
  """Give a FirstOrderFilter another time step and keep its time constant."""
  if first_order_filter.dt != dt:
    rc = first_order_filter.dt * (1 - first_order_filter.alpha) / first_order_filter.alpha
    first_order_filter.dt = dt
    first_order_filter.update_alpha(rc)


class GuiApplicationExt:
  _width: int
  _scale: float
  _scaled_width: int
  _target_fps: int
  _nav_stack: list
  _should_render: bool

  def __init__(self):
    self._show_mouse_coords = SHOW_MOUSE_COORDS
    self._device_fps = self._target_fps
    self._smooth_screen = False

  @property
  def device_fps(self) -> int:
    """The frame rate the device runs the UI at when left alone, and always the driving view's. target_fps is the rate right now."""
    return self._device_fps

  @property
  def smooth_screen_available(self) -> bool:
    """Whether the device runs the UI below 60 FPS (comma 3X), so that the "Smooth Screen" setting changes anything."""
    return self._device_fps < SMOOTH_FPS and not FIXED_FPS

  def set_smooth_screen(self, smooth: bool) -> None:
    self._smooth_screen = smooth

  def update_frame_rate(self) -> None:
    """Draw the menus at 60 FPS with the "Smooth Screen" setting on. A widget with keeps_device_fps, such as the
    driving view, stays at the device's rate: the camera picture comes in at that rate, so more frames only cost
    CPU. So does a screen that is off.

    Called before every frame. What sets up an animation for target_fps when it is created, and is drawn at both
    rates, has to follow the change (see retime_filter)."""
    top = self._nav_stack[-1] if self._nav_stack else None
    smooth = self._smooth_screen and self.smooth_screen_available and self._should_render and not getattr(top, "keeps_device_fps", False)
    fps = SMOOTH_FPS if smooth else self._device_fps
    if fps != self._target_fps:
      self._target_fps = fps
      rl.set_target_fps(fps)

  @staticmethod
  def sunnypilot_ui() -> bool:
    return SUNNYPILOT_UI

  def _draw_mouse_coordinates(self, font):
    coords_text = f"X:{int(rl.get_mouse_position().x)}, Y:{int(rl.get_mouse_position().y)}"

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
