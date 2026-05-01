#include <cmath>

#include "gtest/gtest.h"
#include "sim/motions/BackAndForthMotion.h"

TEST(BackAndForthMotionTest, ManualCreation) {
  Vector3 p1(100, 100, 0);
  Vector3 p2(200, 100, 0);
  BackAndForthMotion* motion = new BackAndForthMotion(p1, p2, 100);

  Vector3 pos = p1;
  Vector3 dum(1, 1, 1);
  Vector3 outPos;
  Vector3 outVel;

  motion->Update(0, dum, pos, outVel, outPos);
  EXPECT_DOUBLE_EQ(outPos.GetArray()[0], p1.GetArray()[0])
      << "Initial position should be p1";
  EXPECT_DOUBLE_EQ(outPos.GetArray()[1], p1.GetArray()[1]);

  motion->Update(0.5, dum, pos, outVel, outPos);
  pos = outPos;
  EXPECT_DOUBLE_EQ(outPos.GetArray()[0], 150) << "Halfway between p1 and p2";
  EXPECT_DOUBLE_EQ(outPos.GetArray()[1], p1.GetArray()[1]);

  motion->Update(0.5, dum, pos, outVel, outPos);
  pos = outPos;
  EXPECT_DOUBLE_EQ(outPos.GetArray()[0], p2.GetArray()[0]) << "Made it to p2";
  EXPECT_DOUBLE_EQ(outPos.GetArray()[1], p2.GetArray()[1]);

  motion->Update(0.25, dum, pos, outVel, outPos);
  pos = outPos;
  motion->Update(0.25, dum, pos, outVel, outPos);
  pos = outPos;
  EXPECT_DOUBLE_EQ(outPos.GetArray()[0], 150) << "Halfway between p1 and p2";
  EXPECT_DOUBLE_EQ(outPos.GetArray()[1], p1.GetArray()[1]);

  motion->Update(0.5, dum, pos, outVel, outPos);
  pos = outPos;
  EXPECT_DOUBLE_EQ(outPos.GetArray()[0], p1.GetArray()[0])
      << "Back to p1 again";
  EXPECT_DOUBLE_EQ(outPos.GetArray()[1], p1.GetArray()[1]);

  motion->Update(0.5, dum, pos, outVel, outPos);
  pos = outPos;
  EXPECT_DOUBLE_EQ(outPos.GetArray()[0], 150) << "Halfway between p1 and p2";
  EXPECT_DOUBLE_EQ(outPos.GetArray()[1], p1.GetArray()[1]);
}