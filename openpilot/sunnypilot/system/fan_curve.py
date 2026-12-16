"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math
from enum import IntEnum

import numpy as np

from openpilot.common.params import Params
from openpilot.common.realtime import DT_HW
from openpilot.system.hardware.fan_controller import OFFSET

TEMPS = tuple(range(45, 91, 5))  # C, where the points of a curve are
DEFAULT_START_TEMP = 60 + OFFSET  # C, where FanController's own ramp starts
HYSTERESIS = 5   # C, the fan stops this far below the temperature it starts at, so it doesn't go on and off all the time
MIN_SPEED = 20   # %, the panda doesn't run the fan any slower
IGNITION_MIN_SPEED = 30  # %, FanController's minimum with the ignition on
SPEED_STEP = 5

# FanStarter, in updates
STALLED = round(3 / DT_HW)
PUSH = round(2 / DT_HW)
PUSH_AGAIN = round(60 / DT_HW)


class FanStrength(IntEnum):
  DEFAULT = 0
  STRONG = 1
  MAXIMUM = 2


# C above the start temperature at which the fan is at 100 %, and its limit in % while parked
RAMPS = {
  FanStrength.DEFAULT: (40, 30),
  FanStrength.STRONG: (20, 60),
  FanStrength.MAXIMUM: (10, 100),
}


def preset(ignition: bool, strength: FanStrength = FanStrength.DEFAULT, start_temp: int = DEFAULT_START_TEMP) -> list[int]:
  """The speed in % at each of TEMPS. Without a strength and a start temperature, it is what FanController does."""
  ramp, parked_limit = RAMPS[strength]
  speeds = [math.ceil((temp - start_temp) / ramp * 100 / SPEED_STEP) * SPEED_STEP for temp in TEMPS]

  if not ignition:
    return [min(max(speed, MIN_SPEED), parked_limit) if temp >= start_temp else 0 for temp, speed in zip(TEMPS, speeds, strict=True)]
  if strength == FanStrength.DEFAULT:
    # once its ramp is above the minimum, the controller's integral is never below that minimum, and comes on top
    speeds = [speed + IGNITION_MIN_SPEED if speed > IGNITION_MIN_SPEED else speed for speed in speeds]
  return [min(max(speed, IGNITION_MIN_SPEED), 100) for speed in speeds]


def start_index(points: list[int]) -> int:
  """The point at which the fan starts. There always is one: a curve is never below the default."""
  return next(i for i, speed in enumerate(points) if speed > 0)


def move_point(points: list[int], index: int, speed: float, ignition: bool) -> list[int]:
  """The curve with one point moved. The others follow where needed, so the fan never slows down as the device gets hotter."""
  speed = round(speed / SPEED_STEP) * SPEED_STEP
  if speed < MIN_SPEED:
    speed = 0 if speed < MIN_SPEED / 2 else MIN_SPEED
  speed = min(max(speed, preset(ignition)[index]), 100)
  return [min(p, speed) for p in points[:index]] + [speed] + [max(p, speed) for p in points[index + 1:]]


def _key(ignition: bool) -> str:
  return "ignition" if ignition else "parked"


def load_curve(params: Params, ignition: bool) -> list[int]:
  """The user's curve, or the default if there is none or it makes no sense."""
  default = preset(ignition)
  curves = params.get("FanCurve")
  points = curves.get(_key(ignition)) if isinstance(curves, dict) else None
  if not isinstance(points, list) or len(points) != len(TEMPS) or not all(isinstance(p, int) and 0 <= p <= 100 for p in points):
    return default

  curve: list[int] = []
  for point, lowest in zip(points, default, strict=True):
    point = max(point, MIN_SPEED) if point > 0 else 0
    curve.append(max(point, lowest, *curve[-1:]))
  return curve


def save_curve(params: Params, ignition: bool, points: list[int]) -> None:
  curves = {_key(i): points if i == ignition else load_curve(params, i) for i in (False, True)}
  if all(curves[_key(i)] == preset(i) for i in (False, True)):
    params.remove("FanCurve")
  else:
    params.put("FanCurve", curves, block=True)


class FanCurve:
  """The user's fan curve on top of FanController: whichever asks for more wins, so no curve can cool the device less
  than the default does."""
  def __init__(self) -> None:
    self._params = Params()
    self._on = False

  def update(self, default_speed: int, cur_temp: float, ignition: bool) -> int:
    points = load_curve(self._params, ignition)
    if points == preset(ignition):
      self._on = False
      return default_speed

    start = start_index(points)
    self._on = ignition or cur_temp >= TEMPS[start] or (self._on and cur_temp > TEMPS[start] - HYSTERESIS)
    if not self._on:
      return default_speed
    return max(default_speed, int(np.interp(cur_temp, TEMPS[start:], points[start:])))


class FanStarter:
  """Gives a fan that should run but stands still a short push. On USB power (5 V) the comma 3X's fan doesn't start below
  100 %, but once it turns, it keeps turning at any speed. On the car's 12 V it starts by itself."""
  def __init__(self) -> None:
    self._stalled = 0
    self._push = 0
    self._wait = 0

  def update(self, speed: int, rpm: int | None) -> int:
    """speed is what the fan should run at, rpm what is measured, None if that isn't known."""
    if speed == 0 or rpm is None:
      self._stalled = self._push = self._wait = 0
      return speed

    self._wait = max(self._wait - 1, 0)
    self._stalled = self._stalled + 1 if rpm == 0 else 0
    if self._stalled >= STALLED and self._wait == 0:
      self._push = PUSH
      self._wait = PUSH_AGAIN

    if self._push > 0:
      self._push -= 1
      return 100
    return speed
