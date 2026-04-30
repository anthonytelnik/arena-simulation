#include "gtest/gtest.h"
#include "sim/SimulationModel.h"

class HandleEventTest : public ::testing::Test {
 public:
  void SetUp() { model = new SimulationModel(); }
  void TearDown() { delete model; }

 protected:
  SimulationModel* model;
};

TEST_F(HandleEventTest, KeyDownSetsKeyTrue) {
  json data;
  data["key"] = "W";
  model->HandleEvent("KeyDown", data);
  EXPECT_TRUE(model->GetInputMap().at("W"));
}

TEST_F(HandleEventTest, KeyUpSetsKeyFalse) {
  json data;
  data["key"] = "W";
  model->HandleEvent("KeyDown", data);
  model->HandleEvent("KeyUp", data);
  EXPECT_FALSE(model->GetInputMap().at("W"));
}

TEST_F(HandleEventTest, UnknownEventDoesNotChangeMap) {
  json data;
  model->HandleEvent("SomeRandomEvent", data);
  EXPECT_TRUE(model->GetInputMap().empty());
}

TEST_F(HandleEventTest, RepeatedPresses) {
  json data;
  data["key"] = "W";
  model->HandleEvent("KeyDown", data);
  model->HandleEvent("KeyDown", data);
  EXPECT_TRUE(model->GetInputMap().at("W"));
}

TEST_F(HandleEventTest, MultipleKeys) {
  json dataW;
  dataW["key"] = "W";
  json dataA;
  dataA["key"] = "A";
  model->HandleEvent("KeyDown", dataW);
  model->HandleEvent("KeyDown", dataA);
  model->HandleEvent("KeyUp", dataA);
  EXPECT_TRUE(model->GetInputMap().at("W"));
  EXPECT_FALSE(model->GetInputMap().at("A"));
}