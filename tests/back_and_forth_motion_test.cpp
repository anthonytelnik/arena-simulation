#include <cmath>

#include "gtest/gtest.h"
#include "sim/SimulationModel.h"
#include "sim/entities/Light.h"
#include "sim/motions/BackAndForthMotion.h"

class BackAndForthMotionTest : public ::testing::Test {
 public:
  void SetUp() {
    model = new SimulationModel();
    light = nullptr;
  }
  void TearDown() {
    delete model;
    delete light;
  }

 protected:
  ISimulationModel* model;
  Light* light;
};

TEST_F(BackAndForthMotionTest, ManualCreation) {
  BackAndForthMotion* motion =
      new BackAndForthMotion(Vector3(100, 100, 0), 50, M_PI, 100);

  Vector3 dum(1, 1, 1);
  Vector3 outPos;
  Vector3 outVel;

  motion->Update(0, dum, dum, outVel, outPos);
  EXPECT_DOUBLE_EQ(outPos.GetArray()[0], 50) << "No rotation";
  EXPECT_DOUBLE_EQ(outPos.GetArray()[1], 100);

  // After 2PI time, has gone 2*PI*Radius * speed / radius
  // velocity = distance / time
  //          = speed * dir vector
  EXPECT_NEAR(outVel.GetArray()[0], 0, .01);
  EXPECT_NEAR(outVel.GetArray()[1], -100, .01)
      << "Tangent vector no
         rotation ";

         motion->Update(M_PI / 2, dum, dum, outVel, outPos);
  EXPECT_DOUBLE_EQ(outPos.GetArray()[0], 150) << "Half a rotation";
  EXPECT_DOUBLE_EQ(outPos.GetArray()[1], 100);

  motion->Update(M_PI / 2, dum, dum, outVel, outPos);
  EXPECT_DOUBLE_EQ(outPos.GetArray()[0], 50) << "Full rotation";
  EXPECT_DOUBLE_EQ(outPos.GetArray()[1], 100);

  motion->Update(M_PI / 4, dum, dum, outVel, outPos);
  EXPECT_DOUBLE_EQ(outPos.GetArray()[0], 100) << "Quarter rotation";
  EXPECT_DOUBLE_EQ(outPos.GetArray()[1], 150) << "Quarter rotation";
}

TEST_F(BackAndForthMotionTest, CreatedWithCreateMotion) {
  json entityJson = json::parse(R"({
      "type" : "light",
      "image" : "/assets/sprites/energy.png",
      "motion": {"type": "around", "center": [900.0, 250.0, 0], "radius" :
      100.0, "speed" : 100.0}, "position" : [300.0, 350.0, 0], "direction" :
      [1.0, 0.0, 0], "speed": 0.0, "radius" : 35.0
    })");

  light = dynamic_cast<Light*>(model->CreateEntity(entityJson));
  ASSERT_NE(light, nullptr);

  EXPECT_NEAR(light->GetPosition()[0], 300, 0.1)
      << "Before updates, starts at initial position";
  EXPECT_NEAR(light->GetPosition()[1], 350, 0.1);

  light->Update(0);

  EXPECT_NEAR(light->GetPosition()[0], 801.3606, 0.1)
      << "After updates, calculuates initial angle";
  EXPECT_NEAR(light->GetPosition()[1], 266.4399, 0.1);

  // This brings light back to angle 0
  light->Update(2.976484506);
  EXPECT_NEAR(light->GetPosition()[0], 1000, 0.1)
      << "After angle = 0, starts 100 from initial position";
  EXPECT_NEAR(light->GetPosition()[1], 250, 0.1);

  light->Update(M_PI * 2);
  EXPECT_NEAR(light->GetPosition()[0], 1000, 0.1)
      << "After angle = 2pi, starts 100 from initial position";
  EXPECT_NEAR(light->GetPosition()[1], 250, 0.1);

  light->Update(M_PI / 2);
  EXPECT_NEAR(light->GetPosition()[0], 900, 0.1) << "Quarter turn";
  EXPECT_NEAR(light->GetPosition()[1], 150, 0.1);
}