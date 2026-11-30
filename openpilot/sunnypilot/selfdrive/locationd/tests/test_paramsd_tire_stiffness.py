"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from opendbc.car.structs import car
from openpilot.cereal import messaging
from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.locationd.paramsd import retrieve_initial_vehicle_params

STEER_RATIO = 14.26
LEARNED_STEER_RATIO = 15.8
LEARNED_ANGLE_OFFSET = 0.7


def car_params(tire_stiffness_factor):
  CP = car.CarParams.new_message()
  CP.carFingerprint = "HYUNDAI_IONIQ_5_N"
  CP.steerRatio = STEER_RATIO
  CP.tireStiffnessFactor = tire_stiffness_factor
  return CP


class TestLearnedSteerRatioAfterTireStiffnessChange(OpenpilotTestCase):
  def setUp(self):
    super().setUp()
    self.params = Params()

  def store_previous_drive(self, tire_stiffness_factor):
    msg = messaging.new_message("vehicleParameters")
    msg.vehicleParameters.steerRatio = LEARNED_STEER_RATIO
    msg.vehicleParameters.stiffnessFactor = 0.95
    msg.vehicleParameters.angleOffsetAverageDeg = LEARNED_ANGLE_OFFSET
    self.params.put("LiveParametersV2", msg.to_bytes(), block=True)
    self.params.put("CarParamsPrevRoute", car_params(tire_stiffness_factor).to_bytes(), block=True)

  def test_kept_while_the_tire_stiffness_is_the_same(self):
    self.store_previous_drive(0.7)

    steer_ratio, stiffness, angle_offset, _ = retrieve_initial_vehicle_params(self.params, car_params(0.7), replay=False, debug=False)

    self.assertAlmostEqual(steer_ratio, LEARNED_STEER_RATIO, places=4)
    self.assertAlmostEqual(angle_offset, LEARNED_ANGLE_OFFSET, places=4)
    self.assertEqual(stiffness, 1.0)
    self.assertIsNotNone(self.params.get("LiveParametersV2"))

  def test_dropped_once_the_tire_stiffness_changed(self):
    # learned with a tire stiffness of 1.3, now driving with 0.7
    self.store_previous_drive(1.3)

    steer_ratio, stiffness, angle_offset, _ = retrieve_initial_vehicle_params(self.params, car_params(0.7), replay=False, debug=False)

    self.assertAlmostEqual(steer_ratio, STEER_RATIO, places=4)
    self.assertEqual(angle_offset, 0.0)
    self.assertEqual(stiffness, 1.0)
    # so that nothing brings the old steering ratio back later
    self.assertIsNone(self.params.get("LiveParametersV2"))
