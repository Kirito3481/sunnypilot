from types import SimpleNamespace

from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.ui.sunnypilot.layouts.sidebar import SidebarSP, temperature_text
from openpilot.selfdrive.ui.ui_state import ui_state

DEVICE_STATE = SimpleNamespace(maxTempC=46.6)


class TestTemperatureText(OpenpilotTestCase):
  def test_celsius_with_metric_units(self):
    assert temperature_text(46.6, True) == "47°C"
    assert temperature_text(0.0, True) == "0°C"
    assert temperature_text(-3.2, True) == "-3°C"

  def test_fahrenheit_otherwise(self):
    assert temperature_text(46.6, False) == "116°F"
    assert temperature_text(0.0, False) == "32°F"
    assert temperature_text(100.0, False) == "212°F"


class TestSidebarSetting(OpenpilotTestCase):
  def setUp(self):
    super().setUp()
    self.addCleanup(setattr, ui_state, "params", ui_state.params)
    self.addCleanup(setattr, ui_state, "is_metric", ui_state.is_metric)
    ui_state.params = Params()  # the UI's own was made before this test got its params folder
    ui_state.is_metric = True

  def test_word_is_kept_by_default(self):
    assert SidebarSP._temperature_value(None, DEVICE_STATE) == ""

  def test_temperature_replaces_the_word_when_turned_on(self):
    ui_state.params.put_bool("SidebarShowTemperature", True, block=True)
    assert SidebarSP._temperature_value(None, DEVICE_STATE) == "47°C"
    ui_state.is_metric = False
    assert SidebarSP._temperature_value(None, DEVICE_STATE) == "116°F"

  def test_turning_it_off_again(self):
    ui_state.params.put_bool("SidebarShowTemperature", True, block=True)
    ui_state.params.put_bool("SidebarShowTemperature", False, block=True)
    assert SidebarSP._temperature_value(None, DEVICE_STATE) == ""
