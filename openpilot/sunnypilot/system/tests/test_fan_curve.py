"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import itertools
import random

from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.system.fan_curve import (DEFAULT_START_TEMP, HYSTERESIS, IGNITION_MIN_SPEED, MIN_SPEED, PUSH, PUSH_AGAIN, STALLED, TEMPS,
                                                   FanCurve, FanStarter, FanStrength, load_curve, move_point, preset, save_curve, start_index)
from openpilot.system.hardware.fan_controller import FanController

STATES = (False, True)  # ignition


def with_curve(ignition: bool, points: list[int]) -> FanCurve:
  save_curve(Params(), ignition, points)
  return FanCurve()


class TestFanCurve(OpenpilotTestCase):
  def test_untouched_by_default(self):
    curve = FanCurve()
    for speed, temp, ignition in itertools.product((0, 17, 30, 100), range(20, 111, 5), STATES):
      assert curve.update(speed, temp, ignition) == speed

  def test_the_default_curve_is_what_the_controller_does(self):
    for ignition in STATES:
      for temp, speed in zip(TEMPS, preset(ignition), strict=True):
        if temp <= 80:  # above that the controller adds to it over time
          stock = FanController(2).update(temp, ignition)
          # a fan that is asked for less than MIN_SPEED runs at MIN_SPEED
          assert temp == DEFAULT_START_TEMP or 0 <= speed - (max(stock, MIN_SPEED) if stock else 0) < 5, (ignition, temp, stock, speed)

  def test_never_less_than_the_default(self):
    # the same temperatures, up and down again, for the fan as it is and with each curve
    rng = random.Random(0)
    temps = [*range(30, 111), *range(110, 29, -1)]
    for ignition in STATES:
      curves = [preset(ignition, strength, start) for strength in FanStrength for start in TEMPS if start <= DEFAULT_START_TEMP]
      for _ in range(30):
        points = preset(ignition)
        for _ in range(5):
          points = move_point(points, rng.randrange(len(TEMPS)), rng.uniform(-20, 120), ignition)
        curves.append(points)

      for points in curves:
        curve, default = with_curve(ignition, points), FanController(2)
        for temp in temps:
          speed = default.update(temp, ignition)
          assert speed <= curve.update(speed, temp, ignition) <= 100, (points, ignition, temp)

  def test_runs_as_drawn(self):
    parked = [0, 20, 40, 40, 60, 60, 60, 60, 60, 100]
    curve = with_curve(False, parked)
    assert [curve.update(0, temp, False) for temp in TEMPS] == parked
    assert curve.update(0, 52.5, False) == 30
    assert curve.update(0, 110, False) == 100

    ignition = [50, 50, 50, 60, 70, 80, 90, 100, 100, 100]
    curve = with_curve(True, ignition)
    assert [curve.update(30, temp, True) for temp in TEMPS] == ignition
    assert curve.update(30, 20, True) == 50  # the fan never stops with the ignition on, so it has no step here

  def test_does_not_go_on_and_off(self):
    curve = with_curve(False, preset(False, FanStrength.DEFAULT, 50))
    assert curve.update(0, 49.9, False) == 0
    assert curve.update(0, 50, False) == MIN_SPEED
    assert curve.update(0, 50 - HYSTERESIS + 0.1, False) == MIN_SPEED
    assert curve.update(0, 50 - HYSTERESIS, False) == 0
    assert curve.update(0, 49.9, False) == 0

  def test_parked_and_ignition_are_separate(self):
    with_curve(False, preset(False, FanStrength.MAXIMUM, 45))
    assert load_curve(Params(), True) == preset(True)
    with_curve(True, preset(True, FanStrength.STRONG))
    assert load_curve(Params(), False) == preset(False, FanStrength.MAXIMUM, 45)
    assert load_curve(Params(), True) == preset(True, FanStrength.STRONG)

  def test_back_to_the_default_leaves_nothing_saved(self):
    for ignition in STATES:
      with_curve(ignition, preset(ignition, FanStrength.STRONG))
      assert Params().get("FanCurve") is not None
      with_curve(ignition, preset(ignition))
      assert Params().get("FanCurve") is None

  def test_move_point(self):
    parked = preset(False)
    assert move_point(parked, 2, 50, False) == [0, 0, 50, 50, 50, 50, 50, 50, 50, 50]  # the hotter ones follow up
    assert move_point([60] * 10, 2, 20, False) == [20, 20, 20, 60, 60, 60, 60, 60, 60, 60]  # the cooler ones follow down
    assert move_point([60] * 10, 2, 0, False)[:4] == [0, 0, 0, 60]
    assert move_point(parked, 9, 0, False) == parked  # not below the default
    assert move_point(parked, 0, 999, False) == [100] * 10
    assert [move_point(parked, 0, speed, False)[0] for speed in (4, 9, 13, 21, 23)] == [0, 20, 20, 20, 25]
    assert move_point([100] * 10, 4, 0, True) == [IGNITION_MIN_SPEED] * 5 + [100] * 5

  def test_presets(self):
    for ignition, strength, start in itertools.product(STATES, FanStrength, (45, 50, 55, 60, 65)):
      points = preset(ignition, strength, start)
      assert points == sorted(points) and max(points) <= 100
      assert all(p >= d for p, d in zip(points, preset(ignition), strict=True))
      assert ignition or TEMPS[start_index(points)] == start

  def test_a_broken_setting_is_the_default(self):
    good = preset(False, FanStrength.STRONG, 50)
    for value in ([], {}, good, {"parked": None}, {"parked": good[:-1]}, {"parked": [*good[:-1], "100"]}, {"parked": [*good[:-1], 101]},
                  {"parked": [-1, *good[1:]]}, {"parked": [float("nan")] * 10}):
      Params().put("FanCurve", value, block=True)
      assert load_curve(Params(), False) == preset(False), value
      assert FanCurve().update(3, 57, False) == 3

  def test_a_saved_curve_is_made_safe(self):
    Params().put("FanCurve", {"parked": [5, 50, 0, 0, 0, 0, 0, 0, 0, 0], "ignition": [0] * 10}, block=True)
    assert load_curve(Params(), False) == [20] + [50] * 9
    assert load_curve(Params(), True) == preset(True)

  def test_a_change_applies_without_a_restart(self):
    curve = FanCurve()
    assert curve.update(0, 57, False) == 0
    with_curve(False, preset(False, FanStrength.DEFAULT, 50))
    assert curve.update(0, 57, False) == 22  # 20 % at 55 C, 25 % at 60 C
    with_curve(False, preset(False))
    assert curve.update(0, 57, False) == 0


class TestFanStarter(OpenpilotTestCase):
  def test_leaves_a_running_fan_alone(self):
    starter = FanStarter()
    assert [starter.update(30, rpm) for rpm in (0, 0, 800, *[2400] * 300)] == [30] * 303  # it takes a moment to start

  def test_leaves_a_stopped_fan_alone(self):
    starter = FanStarter()
    assert [starter.update(0, 0) for _ in range(300)] == [0] * 300

  def test_pushes_a_fan_that_does_not_start(self):
    starter, rpm, speeds = FanStarter(), 0, []
    for _ in range(300):
      speeds.append(starter.update(20, rpm))
      rpm = 2000 if speeds[-1] == 100 else 180 if rpm else 0  # on 5 V
    assert speeds == [20] * (STALLED - 1) + [100] * PUSH + [20] * (300 - STALLED + 1 - PUSH)

  def test_tries_again_now_and_then(self):
    starter = FanStarter()
    speeds = [starter.update(20, 0) for _ in range(STALLED - 1 + 3 * PUSH_AGAIN)]
    assert speeds == [20] * (STALLED - 1) + ([100] * PUSH + [20] * (PUSH_AGAIN - PUSH)) * 3

  def test_pushes_at_once_after_a_stop(self):
    starter = FanStarter()
    for _ in range(2):
      assert [starter.update(20, 0) for _ in range(STALLED)] == [20] * (STALLED - 1) + [100]
      assert starter.update(0, 1500) == 0

  def test_does_nothing_without_a_measurement(self):
    starter = FanStarter()
    assert [starter.update(20, None) for _ in range(300)] == [20] * 300
