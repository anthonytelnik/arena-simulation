#include "gtest/gtest.h"
#include "sim/SimulationModel.h"
#include "sim/motions/AroundMotion.h"
#include "sim/motions/BackAndForthMotion.h"
#include "sim/motions/BounceMotion.h"
#include "sim/motions/BraitenbergMotion.h"
#include "sim/motions/ChargeLevelMotion.h"
#include "sim/motions/CompositeMotion.h"
#include "sim/motions/DefaultMotion.h"
#include "sim/motions/DifferentialDriveMotion.h"
#include "sim/motions/InverseWeightedMotion.h"
#include "sim/motions/KeyboardMotion.h"
#include "sim/motions/PercentMotion.h"

class CreateMotionTest : public ::testing::Test {
 public:
  void SetUp() { model = new SimulationModel(); }
  void TearDown() { delete model; }

  IMotion* MakeMotion(const json& j) {
    return model->CreateMotion(Vector3(0, 0, 0), Vector3(1, 0, 0), 10.0, j);
  }

 protected:
  SimulationModel* model;
};

TEST_F(CreateMotionTest, DefaultMotion) {
  IMotion* m = MakeMotion({{"type", "default"}});
  ASSERT_NE(dynamic_cast<DefaultMotion*>(m), nullptr)
      << "Motion should not be null";
  delete m;
}

TEST_F(CreateMotionTest, BounceMotion) {
  IMotion* m = MakeMotion({{"type", "bounce"}, {"speed", 100.0}});
  BounceMotion* casted = dynamic_cast<BounceMotion*>(m);
  ASSERT_NE(casted, nullptr) << "Motion should not be null";
  EXPECT_DOUBLE_EQ(casted->GetSpeed(), 100.0);
  delete m;
}

TEST_F(CreateMotionTest, SimpleMotion) {
  IMotion* m = MakeMotion({{"type", "simple"}, {"speed", 100.0}});
  ASSERT_NE(dynamic_cast<BounceMotion*>(m), nullptr)
      << "Motion should not be null";
  delete m;
}

TEST_F(CreateMotionTest, AroundMotion) {
  IMotion* m = MakeMotion({{"type", "around"},
                           {"center", {0, 0, 0}},
                           {"radius", 50.0},
                           {"speed", 100.0}});
  AroundMotion* casted = dynamic_cast<AroundMotion*>(m);
  ASSERT_NE(casted, nullptr) << "Motion should not be null";
  EXPECT_DOUBLE_EQ(casted->GetSpeed(), 100.0);
  delete m;
}

TEST_F(CreateMotionTest, BackAndForthMotion) {
  IMotion* m = MakeMotion({{"type", "back_and_forth"},
                           {"points", {{0, 0, 0}, {10, 0, 0}}},
                           {"speed", 100.0}});
  BackAndForthMotion* casted = dynamic_cast<BackAndForthMotion*>(m);
  ASSERT_NE(casted, nullptr) << "Motion should not be null";
  EXPECT_DOUBLE_EQ(casted->GetSpeed(), 100.0);
  delete m;
}

TEST_F(CreateMotionTest, DifferentialDriveMotion) {
  IMotion* m = MakeMotion({{"type", "differential_drive"}, {"speed", 100.0}});
  DifferentialDriveMotion* casted = dynamic_cast<DifferentialDriveMotion*>(m);
  ASSERT_NE(casted, nullptr) << "Motion should not be null";
  EXPECT_DOUBLE_EQ(casted->GetSpeed(), 100.0);
  delete m;
}

TEST_F(CreateMotionTest, KeyboardMotion) {
  IMotion* m = MakeMotion(
      {{"type", "keyboard"}, {"speed", 100.0}, {"keys", {"w", "a", "s", "d"}}});
  ASSERT_NE(dynamic_cast<KeyboardMotion*>(m), nullptr)
      << "Motion should not be null";
  delete m;
}

TEST_F(CreateMotionTest, BraitenbergMotion_Love) {
  IMotion* m = MakeMotion({{"type", "love"}, {"speed", 100.0}});
  BraitenbergMotion* casted = dynamic_cast<BraitenbergMotion*>(m);
  ASSERT_NE(casted, nullptr) << "Motion should not be null";
  EXPECT_DOUBLE_EQ(casted->GetSpeed(), 100.0);
  delete m;
}

TEST_F(CreateMotionTest, BraitenbergMotion_Fear) {
  IMotion* m = MakeMotion({{"type", "fear"}, {"speed", 100.0}});
  ASSERT_NE(dynamic_cast<BraitenbergMotion*>(m), nullptr)
      << "Motion should not be null";
  delete m;
}

TEST_F(CreateMotionTest, BraitenbergMotion_Aggression) {
  IMotion* m = MakeMotion({{"type", "aggression"}, {"speed", 100.0}});
  ASSERT_NE(dynamic_cast<BraitenbergMotion*>(m), nullptr)
      << "Motion should not be null";
  delete m;
}

TEST_F(CreateMotionTest, BraitenbergMotion_Explore) {
  IMotion* m = MakeMotion({{"type", "explore"}, {"speed", 100.0}});
  ASSERT_NE(dynamic_cast<BraitenbergMotion*>(m), nullptr)
      << "Motion should not be null";
  delete m;
}

TEST_F(CreateMotionTest, BraitenbergMotion_BehaviorKey) {
  IMotion* m = MakeMotion({{"type", "braitenberg_behavior"},
                           {"behavior", "love"},
                           {"speed", 100.0}});
  ASSERT_NE(dynamic_cast<BraitenbergMotion*>(m), nullptr)
      << "Motion should not be null";
  delete m;
}

TEST_F(CreateMotionTest, CompositeMotion) {
  IMotion* m = MakeMotion(
      {{"type", "composite"}, {"children", {{{"type", "default"}}}}});
  ASSERT_NE(dynamic_cast<CompositeMotion*>(m), nullptr)
      << "Motion should not be null";
  delete m;
}

TEST_F(CreateMotionTest, CompositeMotion_MultipleChildren) {
  IMotion* m = MakeMotion(
      {{"type", "composite"},
       {"children",
        {{{"type", "default"}}, {{"type", "bounce"}, {"speed", 100.0}}}}});

  ASSERT_NE(dynamic_cast<CompositeMotion*>(m), nullptr)
      << "Motion should not be null";
  delete m;
}

TEST_F(CreateMotionTest, InverseWeightedMotion) {
  IMotion* m = MakeMotion({{"type", "inverse-weighted"},
                           {"entity-type", {"light"}},
                           {"search-radius", 50.0},
                           {"children", {{{"type", "default"}}}}});
  ASSERT_NE(dynamic_cast<InverseWeightedMotion*>(m), nullptr)
      << "Motion should not be null";
  delete m;
}

TEST_F(CreateMotionTest, PercentMotion) {
  IMotion* m = MakeMotion({{"type", "percent"},
                           {"percentages", {1.0}},
                           {"children", {{{"type", "default"}}}}});
  ASSERT_NE(dynamic_cast<PercentMotion*>(m), nullptr)
      << "Motion should not be null";
  delete m;
}

TEST_F(CreateMotionTest, ChargeLevelMotion) {
  IMotion* m = MakeMotion({{"type", "charge-level"},
                           {"thresholds", {50.0}},
                           {"children", {{{"type", "default"}}}}});
  ASSERT_NE(dynamic_cast<ChargeLevelMotion*>(m), nullptr)
      << "Motion should not be null";
  delete m;
}

TEST_F(CreateMotionTest, AroundMotion_MissingKeys) {
  IMotion* m = MakeMotion({{"type", "around"}, {"speed", 100.0}});
  ASSERT_NE(dynamic_cast<DefaultMotion*>(m), nullptr)
      << "Motion should not be null";
  delete m;
}

TEST_F(CreateMotionTest, BackAndForth_MissingPoints) {
  IMotion* m = MakeMotion({{"type", "back_and_forth"}, {"speed", 100.0}});
  ASSERT_NE(dynamic_cast<DefaultMotion*>(m), nullptr)
      << "Motion should not be null";
  delete m;
}

TEST_F(CreateMotionTest, InvalidTypeDefaults) {
  IMotion* m = MakeMotion({{"type", "this_is_fake"}});
  ASSERT_NE(dynamic_cast<DefaultMotion*>(m), nullptr)
      << "Motion should not be null";
  delete m;
}