#include <gtest/gtest.h>

#include <unordered_map>

#include "sim/motions/KeyboardMotion.h"

TEST(KeyboardMotionTest, ManualCreation) {
  std::unordered_map<std::string, bool> input_map(
      {{"w", false}, {"a", false}, {"s", false}, {"d", false}});
  KeyboardMotion* motion =
      new KeyboardMotion(1000, 1000, 30, 100, "w", "d", "s", "a", &input_map);

  Vector3 pos(100, 100, 0);
  Vector3 dum(1, 1, 1);
  Vector3 outPos;
  Vector3 outVel;

  motion->Update(10, dum, pos, outVel, outPos);
  EXPECT_EQ(outPos.GetArray()[0], 100) << "Shouldn't move without input";
  EXPECT_EQ(outPos.GetArray()[1], 100) << "Shouldn't move without input";

  // Go forwards
  input_map["w"] = true;
  motion->Update(1, dum, pos, outVel, outPos);
  EXPECT_GT(outPos.GetArray()[1], pos.GetArray()[1]) << "Go forwards";
  EXPECT_EQ(outPos.GetArray()[0], pos.GetArray()[0]);
  pos = outPos;

  // Stall
  input_map["s"] = true;
  motion->Update(1, dum, pos, outVel, outPos);
  EXPECT_DOUBLE_EQ(outPos.GetArray()[0], pos.GetArray()[0])
      << "Forward and backwards clicked at same time";
  EXPECT_DOUBLE_EQ(outPos.GetArray()[1], pos.GetArray()[1])
      << "Forward and backwards clicked at same time";

  // Go backwards
  input_map["w"] = false;
  motion->Update(1, dum, pos, outVel, outPos);
  EXPECT_LT(outPos.GetArray()[1], pos.GetArray()[1]) << "Go backwards";
  EXPECT_EQ(outPos.GetArray()[0], pos.GetArray()[0]);
  pos = outPos;

  // Go right
  input_map["s"] = false;
  input_map["d"] = true;
  motion->Update(1, dum, pos, outVel, outPos);
  EXPECT_GT(outPos.GetArray()[0], pos.GetArray()[0]) << "Go right";
  EXPECT_EQ(outPos.GetArray()[1], pos.GetArray()[1]);
  pos = outPos;

  // Go left
  input_map["d"] = false;
  input_map["a"] = true;
  motion->Update(1, dum, pos, outVel, outPos);
  EXPECT_LT(outPos.GetArray()[0], pos.GetArray()[0]) << "Go left";
  EXPECT_EQ(outPos.GetArray()[1], pos.GetArray()[1]);
  pos = outPos;

  // Go in two directions
  input_map["s"] = true;
  motion->Update(1, dum, pos, outVel, outPos);
  EXPECT_LT(outPos.GetArray()[0], pos.GetArray()[0]) << "Go left and down";
  EXPECT_LT(outPos.GetArray()[1], pos.GetArray()[1]);
}