#include <gtest/gtest.h>

#include "sim/motions/DifferentialDriveMotion.h"

TEST(DdkMotionTest, ManualCreation) {
  DifferentialDriveMotion* motion = new DifferentialDriveMotion(20, 100);

  // Go in circles
  motion->SetWheelVelocities(100, 0);

  Vector3 pos(100, 100, 0);
  Vector3 vel(1, 0, 0);
  Vector3 outPos;
  Vector3 outVel;

  motion->Update(100, vel, pos, outVel, outPos);

  EXPECT_NEAR(outPos.GetArray()[0], 100, 20)
      << "Going in circles, should stay near its origin";
  EXPECT_NEAR(outPos.GetArray()[1], 100, 20)
      << "Going in circles, should stay near its origin";

  motion->SetWheelVelocities(100, 100);
  pos = Vector3(100, 100, 0);
  vel = Vector3(1, 1, 0);
  for (int i = 0; i < 100; i++) {
    motion->Update(0.002, vel, pos, outVel, outPos);
    pos = outPos;
    vel = outVel;
  }

  EXPECT_NEAR(pos.GetArray()[0], 114.14, 1) << "Going in straight line";
  EXPECT_NEAR(pos.GetArray()[1], 114.14, 1) << "Straight line";

  delete motion;
}