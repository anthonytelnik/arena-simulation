#include <cmath>

#include "gtest/gtest.h"
#include "sim/motions/BounceMotion.h"

TEST(BounceMotionTest, ManualCreation) {
  double radius = 2;
  // 3 4 5 triangel
  // Should hit back and forth across the corners perfectly
  double arenaWidth = 31;
  double arenaHeight = 41;
  BounceMotion* motion = new BounceMotion(radius, arenaWidth, arenaHeight, 50);

  Vector3 pos(16, 21, 0);
  Vector3 vel(0.6, 0.8, 0);
  Vector3 outPos;
  Vector3 outVel;

  motion->Update(0, vel, pos, outVel, outPos);
  EXPECT_DOUBLE_EQ(outPos.GetArray()[0], 16)
      << "Initial position should be 16, 21";
  EXPECT_DOUBLE_EQ(outPos.GetArray()[1], 21);

  //   motion->Update(0.5, vel, pos, outVel, outPos);
  //   pos = outPos;
  //   vel = outVel;
  //   EXPECT_DOUBLE_EQ(outPos.GetArray()[0], 16) << "Halfway between p1 and
  //   p2"; EXPECT_DOUBLE_EQ(outPos.GetArray()[1], 21);

  motion->Update(0.5, vel, pos, outVel, outPos);
  pos = outPos;
  vel = outVel;
  EXPECT_DOUBLE_EQ(outPos.GetArray()[0], 31) << "Made it to other corner";
  EXPECT_DOUBLE_EQ(outPos.GetArray()[1], 41);

  motion->Update(0.25, vel, pos, outVel, outPos);
  pos = outPos;
  vel = outVel;
  motion->Update(0.25, vel, pos, outVel, outPos);
  pos = outPos;
  vel = outVel;
  EXPECT_DOUBLE_EQ(outPos.GetArray()[0], 16) << "Halfway between p1 and p2";
  EXPECT_DOUBLE_EQ(outPos.GetArray()[1], 21);

  motion->Update(0.50, vel, pos, outVel, outPos);
  pos = outPos;
  vel = outVel;
  EXPECT_DOUBLE_EQ(outPos.GetArray()[0], 1) << "Back to p1 again";
  EXPECT_DOUBLE_EQ(outPos.GetArray()[1], 1);

  motion->Update(0.50, vel, pos, outVel, outPos);
  pos = outPos;
  vel = outVel;
  EXPECT_DOUBLE_EQ(outPos.GetArray()[0], 16) << "Halfway between p1 and p2";
  EXPECT_DOUBLE_EQ(outPos.GetArray()[1], 21);
}