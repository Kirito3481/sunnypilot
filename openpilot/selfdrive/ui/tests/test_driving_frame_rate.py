from unittest import mock

from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.system.ui.sunnypilot.lib import application
from openpilot.system.ui.sunnypilot.lib.application import HIGH_FRAME_RATE, GuiApplicationExt, retime_filter


class Screen:
  """A widget that says what frame rate it was built for."""
  def __init__(self, fps=None):
    self.fps = fps

  def frame_rate(self):
    return self.fps


def make_app(stock_fps=20, high_frame_rate=True, started_at=None, one_frame_rate=False):
  """The app as it is on a device whose screen runs at stock_fps, with the setting on or off."""
  Params().put_bool("ScreenHighFrameRate", high_frame_rate)
  with mock.patch.object(application, "ONE_FRAME_RATE", one_frame_rate):
    fps = GuiApplicationExt.default_fps(stock_fps)
  app = GuiApplicationExt()
  # what GuiApplication, which the frame loop runs in, holds
  app._target_fps = fps if started_at is None else started_at
  app._nav_stack = []
  return app


class TestDrivingFrameRate(OpenpilotTestCase):
  def setUp(self):
    patcher = mock.patch.object(application.rl, "set_target_fps")
    self.set_target_fps = patcher.start()
    self.addCleanup(patcher.stop)
    self.addCleanup(GuiApplicationExt.default_fps, HIGH_FRAME_RATE)  # no rate is left behind for other tests

  def test_driving_view_keeps_the_device_rate_when_the_setting_raises_the_ui(self):
    app = make_app()
    assert app._target_fps == HIGH_FRAME_RATE
    assert app.driving_fps == 20

  def test_one_rate_without_the_setting(self):
    app = make_app(high_frame_rate=False)
    assert app._target_fps == app.driving_fps == 20

  def test_one_rate_on_a_screen_already_at_60(self):
    app = make_app(stock_fps=60)
    assert app._target_fps == app.driving_fps == 60

  def test_one_rate_where_one_is_asked_for(self):
    app = make_app(one_frame_rate=True)
    assert app._target_fps == app.driving_fps == HIGH_FRAME_RATE

  def test_one_rate_when_the_frame_loop_was_started_at_a_rate_of_its_own(self):
    app = make_app(started_at=30)
    assert app.driving_fps == 30

  def test_frame_loop_goes_over_to_the_rate_of_the_widget_on_top_and_back(self):
    app = make_app()
    menu, driving = Screen(), Screen(app.driving_fps)
    app._nav_stack = [menu]
    app.follow_frame_rate()
    assert app._target_fps == 60
    self.set_target_fps.assert_not_called()

    app._nav_stack = [driving]
    app.follow_frame_rate()
    assert app._target_fps == 20
    self.set_target_fps.assert_called_once_with(20)

    app.follow_frame_rate()  # nothing changed
    self.set_target_fps.assert_called_once_with(20)

    app._nav_stack = [driving, menu]  # a dialog over the driving view
    app.follow_frame_rate()
    assert app._target_fps == 60
    self.set_target_fps.assert_called_with(60)

    app._nav_stack = [driving, object()]  # a widget that does not say is drawn at the UI's rate too
    app.follow_frame_rate()
    assert app._target_fps == 60

    app._nav_stack.pop()
    app.follow_frame_rate()
    assert app._target_fps == 20
    assert self.set_target_fps.call_count == 3

  def test_driving_rate_is_the_same_whatever_is_on_screen(self):
    app = make_app()
    driving = Screen(app.driving_fps)
    for stack in ([driving], [driving, Screen()], [driving]):
      app._nav_stack = stack
      app.follow_frame_rate()
      assert app.driving_fps == 20

  def test_nothing_happens_where_there_is_one_rate(self):
    for device in ({"high_frame_rate": False}, {"stock_fps": 60}, {"one_frame_rate": True}, {"started_at": 30}):
      app = make_app(**device)
      fps = app._target_fps
      app._nav_stack = [Screen(app.driving_fps)]
      app.follow_frame_rate()
      app._nav_stack = [Screen()]
      app.follow_frame_rate()
      assert app._target_fps == fps
    self.set_target_fps.assert_not_called()

  def test_nothing_on_screen_changes_nothing(self):
    app = make_app()
    app.follow_frame_rate()
    assert app._target_fps == 60
    self.set_target_fps.assert_not_called()

  def test_widgets_of_the_driving_view_are_built_at_its_rate(self):
    app = make_app()
    seen = []
    assert app.built_for_driving(lambda: seen.append(app._target_fps) or "widget") == "widget"
    assert seen == [20]
    assert app._target_fps == 60
    self.set_target_fps.assert_not_called()  # the frame loop itself stays as it is

  def test_rate_is_put_back_when_building_fails(self):
    app = make_app()

    def build():
      raise RuntimeError("no camera")

    with self.assertRaises(RuntimeError):
      app.built_for_driving(build)
    assert app._target_fps == 60

  def test_listeners_hear_of_every_change(self):
    app = make_app()
    heard = []
    app.on_frame_rate_change(heard.append)
    driving = Screen(app.driving_fps)
    for stack in ([driving], [driving], [Screen()], [driving]):
      app._nav_stack = stack
      app.follow_frame_rate()
    assert heard == [20, 60, 20]

  def test_frame_rate_is_not_judged_right_after_a_change(self):
    app = make_app()
    assert not app._frame_rate_settling()
    app._nav_stack = [Screen(app.driving_fps)]
    app.follow_frame_rate()
    assert app._frame_rate_settling()


class TestRetimeFilter(OpenpilotTestCase):
  def test_time_constant_is_kept(self):
    f = FirstOrderFilter(50.0, 10.0, 1 / 60)
    retime_filter(f, 1 / 20)
    assert f.dt == 1 / 20
    self.assertAlmostEqual(f.alpha, FirstOrderFilter(50.0, 10.0, 1 / 20).alpha)
    assert f.x == 50.0
    retime_filter(f, 1 / 60)
    self.assertAlmostEqual(f.alpha, FirstOrderFilter(50.0, 10.0, 1 / 60).alpha)

  def test_filter_moves_as_fast_at_either_rate(self):
    # ten seconds towards 100: 600 steps at 60 a second, or 200 at 20 a second after the change
    fast = FirstOrderFilter(0.0, 10.0, 1 / 60)
    slow = FirstOrderFilter(0.0, 10.0, 1 / 60)
    retime_filter(slow, 1 / 20)
    for _ in range(600):
      fast.update(100.0)
    for _ in range(200):
      slow.update(100.0)
    self.assertAlmostEqual(fast.x, slow.x, delta=0.2)
    # and what it would be without the change: a third of the way in time
    unchanged = FirstOrderFilter(0.0, 10.0, 1 / 60)
    for _ in range(200):
      unchanged.update(100.0)
    assert unchanged.x < fast.x - 30
