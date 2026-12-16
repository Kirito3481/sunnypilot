"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from types import SimpleNamespace
from unittest import mock

from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.system.ui.sunnypilot.lib import application
from openpilot.system.ui.sunnypilot.lib.application import GuiApplicationExt, retime_filter

MENU = SimpleNamespace()
DRIVING = SimpleNamespace(keeps_device_fps=True)


class App(GuiApplicationExt):
  """The part of GuiApplication the frame rate depends on."""
  def __init__(self, device_fps: int, smooth: bool = False):
    self._target_fps = device_fps
    self._nav_stack = [MENU]
    self._should_render = True
    super().__init__()
    self.set_smooth_screen(smooth)

  def fps(self, *stack) -> int:
    self._nav_stack = list(stack)
    self.update_frame_rate()
    return self._target_fps


class TestSmoothScreen(OpenpilotTestCase):
  def setUp(self):
    patcher = mock.patch.object(application.rl, "set_target_fps")
    self.set_target_fps = patcher.start()
    self.addCleanup(patcher.stop)

  def test_off_by_default(self):
    assert Params().get("ScreenHighFrameRate", return_default=True) is False
    assert App(20).fps(MENU) == 20
    self.set_target_fps.assert_not_called()

  def test_applies_at_once_and_back(self):
    app = App(20)
    app.set_smooth_screen(True)
    assert app.fps(MENU) == 60
    assert app.fps(MENU) == 60
    self.set_target_fps.assert_called_once_with(60)
    app.set_smooth_screen(False)
    assert app.fps(MENU) == 20
    self.set_target_fps.assert_called_with(20)

  def test_driving_view_keeps_the_device_rate(self):
    app = App(20, smooth=True)
    assert app.fps(DRIVING) == 20
    assert app.fps(DRIVING, MENU) == 60  # a dialog over it
    assert app.fps(DRIVING) == 20
    assert app.device_fps == 20

  def test_screen_off_keeps_the_device_rate(self):
    app = App(20, smooth=True)
    app._should_render = False
    assert app.fps(MENU) == 20
    app._should_render = True
    assert app.fps(MENU) == 60

  def test_nothing_on_screen(self):
    assert App(20, smooth=True).fps() == 60

  def test_no_change_where_the_screen_is_at_60_already(self):
    app = App(60, smooth=True)
    assert not app.smooth_screen_available
    assert app.fps(MENU) == app.fps(DRIVING) == 60
    self.set_target_fps.assert_not_called()

  def test_no_change_where_the_rate_is_fixed(self):
    with mock.patch.object(application, "FIXED_FPS", True):
      app = App(20, smooth=True)
      assert not app.smooth_screen_available
      assert app.fps(MENU) == 20
    self.set_target_fps.assert_not_called()

  def test_retimed_filter_takes_the_same_time(self):
    slow, fast = FirstOrderFilter(0.0, 0.5, 1 / 20), FirstOrderFilter(0.0, 0.5, 1 / 20)
    retime_filter(fast, 1 / 60)
    same = FirstOrderFilter(0.0, 0.5, 1 / 60)
    for _ in range(20):
      slow.update(1.0)
    for _ in range(60):
      fast.update(1.0)
      same.update(1.0)
    self.assertAlmostEqual(fast.x, same.x)
    self.assertAlmostEqual(fast.x, slow.x, delta=0.02)
    retime_filter(fast, 1 / 20)
    self.assertAlmostEqual(fast.alpha, slow.alpha)
