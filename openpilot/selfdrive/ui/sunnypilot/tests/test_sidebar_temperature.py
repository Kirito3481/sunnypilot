"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from types import SimpleNamespace
from unittest import mock

import raylib_nb as rl

from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase


class FakeSubMaster(dict):
  def __init__(self, temp: float, seen: bool = True):
    super().__init__(deviceState=SimpleNamespace(maxTempC=temp))
    self.seen = {"deviceState": seen}


class TestSidebarTemperature(OpenpilotTestCase):
  def setUp(self):
    # importing this subscribes to messages, which needs the prefix of the test
    from openpilot.selfdrive.ui.sunnypilot.layouts import sidebar
    self.sidebar = sidebar

  def temp_tile(self, on: bool, temp: float = 57.4, seen: bool = True, status: str = "GOOD", color: rl.Color = rl.WHITE) -> tuple[str, str, rl.Color]:
    MetricData = self.sidebar.MetricData
    other = MetricData("OTHER", "ONLINE", rl.WHITE)
    bar = SimpleNamespace(_sunnylink_status=other)
    with mock.patch.object(self.sidebar, "ui_state", SimpleNamespace(sidebar_temperature=on, sm=FakeSubMaster(temp, seen))):
      metrics, _, _ = self.sidebar.SidebarSP._draw_metrics_w_sunnylink(bar, rl.Rectangle(0, 0, 300, 1080), MetricData("TEMP", status, color), other, other)
    assert metrics[1:] == [other] * 3
    return metrics[0].label, metrics[0].value, metrics[0].color

  def test_off_by_default(self):
    assert Params().get("SidebarTemperature", return_default=True) is False

  def test_off_shows_the_status(self):
    assert self.temp_tile(False) == ("TEMP", "GOOD", rl.WHITE)

  def test_on_shows_the_temperature(self):
    assert self.temp_tile(True) == ("TEMP", "57°C", rl.WHITE)

  def test_a_hot_device_stays_red(self):
    assert self.temp_tile(True, 98.6, status="HIGH", color=rl.RED) == ("TEMP", "99°C", rl.RED)

  def test_no_number_before_there_is_one(self):
    assert self.temp_tile(True, 0, seen=False) == ("TEMP", "GOOD", rl.WHITE)
