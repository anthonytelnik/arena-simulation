#include <gtest/gtest.h>

#include "sim/motions/DefaultMotion.h"

TEST(DefaultMotionTest, ManualCreation) {
  DefaultMotion* motion = new DefaultMotion();

  Vector3 pos(1, 1, 1);
  Vector3 vel(100, 0, 0);
  Vector3 outPos;
  Vector3 outVel;

  motion->Update(10, vel, pos, outVel, outPos);
  EXPECT_DOUBLE_EQ(outPos.GetArray()[0], 1) << "Nothing should change";
  EXPECT_DOUBLE_EQ(outPos.GetArray()[1], 1);
  EXPECT_DOUBLE_EQ(outPos.GetArray()[2], 1);

  EXPECT_DOUBLE_EQ(outVel.GetArray()[0], 100);
  EXPECT_DOUBLE_EQ(outVel.GetArray()[1], 0);
  EXPECT_DOUBLE_EQ(outVel.GetArray()[2], 0);
}