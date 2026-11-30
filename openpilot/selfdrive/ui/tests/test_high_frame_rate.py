from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.system.ui.sunnypilot.lib.application import HIGH_FRAME_RATE, GuiApplicationExt


class TestHighFrameRate(OpenpilotTestCase):
  def test_device_rate_is_kept_by_default(self):
    assert GuiApplicationExt.default_fps(20) == 20
    assert GuiApplicationExt.high_frame_rate_available()

  def test_setting_raises_a_slow_screen_to_60(self):
    Params().put_bool("ScreenHighFrameRate", True)
    assert GuiApplicationExt.default_fps(20) == HIGH_FRAME_RATE == 60

  def test_setting_off_again(self):
    params = Params()
    params.put_bool("ScreenHighFrameRate", True)
    params.put_bool("ScreenHighFrameRate", False)
    assert GuiApplicationExt.default_fps(20) == 20

  def test_screen_already_at_60_is_untouched(self):
    Params().put_bool("ScreenHighFrameRate", True)
    assert GuiApplicationExt.default_fps(60) == 60
    assert not GuiApplicationExt.high_frame_rate_available()


class TestShowFrameRate(OpenpilotTestCase):
  def test_counter_is_off_by_default(self):
    assert not GuiApplicationExt()._show_frame_rate

  def test_counter_follows_the_setting_at_start(self):
    Params().put_bool("ScreenShowFrameRate", True)
    assert GuiApplicationExt()._show_frame_rate

  def test_counter_can_be_switched_while_running(self):
    app = GuiApplicationExt()
    app.set_show_frame_rate(True)
    assert app._show_frame_rate
    app.set_show_frame_rate(False)
    assert not app._show_frame_rate
