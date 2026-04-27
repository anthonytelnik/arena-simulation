#include "gtest/gtest.h"
#include "sim/SimulationModel.h"

class CreateEntityTest : public ::testing::Test {
 public:
  void SetUp() { model = new SimulationModel(); }
  void TearDown() {
    delete model;
    delete entity;
  }

 protected:
  ISimulationModel* model;
  IEntity* entity;
};

TEST_F(CreateEntityTest, ReturnsNullForEmptyJson) {
  json emptyObj = json::parse("{}");
  entity = model->CreateEntity(emptyObj);

  EXPECT_EQ(entity, nullptr) << "Empty JSON should return a nullptr";
}

TEST_F(CreateEntityTest, EntityMissingType) {
  json entityJson = R"([{
            "image" : "/assets/sprites/robot3.png",
            "motion": {"type": "simple", "speed" : 100.0},
            "position" : [100.0, 350.0, 0], 
            "direction" : [1.0, -1.0, 0],
            "radius" : 50.0
        }])";
  entity = model->CreateEntity(entityJson);

  EXPECT_EQ(entity, nullptr) << "Entities missing a type should be null";
}

TEST_F(CreateEntityTest, EntityMissingPosition) {
  json entityJson = R"([{
            "type" : "robot", 
            "image" : "/assets/sprites/robot3.png",
            "motion": {"type": "simple", "speed" : 100.0},
            "direction" : [1.0, -1.0, 0],
            "radius" : 50.0
        }])";
  entity = model->CreateEntity(entityJson);

  EXPECT_EQ(entity, nullptr) << "Entities missing a position should be null";
}

TEST_F(CreateEntityTest, EntityMissingDirection) {
  json entityJson = R"([{
            "type" : "robot", 
            "image" : "/assets/sprites/robot3.png",
            "motion": {"type": "simple", "speed" : 100.0},
            "position" : [100.0, 350.0, 0], 
            "radius" : 50.0
        }])";
  entity = model->CreateEntity(entityJson);

  EXPECT_EQ(entity, nullptr) << "Entities missing a direction should be null";
}

TEST_F(CreateEntityTest, EntityMissingRadius) {
  json entityJson = R"([{
            "type" : "robot", 
            "image" : "/assets/sprites/robot3.png",
            "motion": {"type": "simple", "speed" : 100.0},
            "position" : [100.0, 350.0, 0], 
            "direction" : [1.0, -1.0, 0],
        }])";
  entity = model->CreateEntity(entityJson);

  EXPECT_EQ(entity, nullptr) << "Entities missing a radius should be null";
}

TEST_F(CreateEntityTest, EntityMissingMotion) {
  json entityJson = R"([{
            "type" : "robot", 
            "image" : "/assets/sprites/robot3.png",
            "motion": {"type": "simple", "speed" : 100.0},
            "position" : [100.0, 350.0, 0], 
            "direction" : [1.0, -1.0, 0],
        }])";
  entity = model->CreateEntity(entityJson);

  ASSERT_NE(entity, nullptr)
      << "Entities only missing \"motion\" shouldn't be null";

  // Need to check if the motion is default or not
}
