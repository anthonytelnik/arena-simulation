#include "gtest/gtest.h"
#include "sim/SimulationModel.h"
#include "sim/entities/BraitenbergVehicle.h"
#include "sim/entities/Energy.h"
#include "sim/entities/EntityBase.h"
#include "sim/entities/Light.h"
#include "sim/entities/Predator.h"
#include "sim/entities/Robot.h"
#include "sim/entities/Water.h"
#include "sim/motions/DefaultMotion.h"

class CreateEntityTest : public ::testing::Test {
 public:
  void SetUp() {
    model = new SimulationModel();
    entity = nullptr;
  }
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
  json entityJson = json::parse(R"({
            "image" : "/assets/sprites/robot3.png",
            "motion": {"type": "bounce", "speed" : 100.0},
            "position" : [100.0, 350.0, 0], 
            "direction" : [1.0, -1.0, 0],
            "radius" : 50.0
        })");
  entity = model->CreateEntity(entityJson);

  EXPECT_EQ(entity, nullptr) << "Entities missing a type should be null";
}

TEST_F(CreateEntityTest, EntityMissingPosition) {
  json entityJson = json::parse(R"({
            "type" : "robot", 
            "image" : "/assets/sprites/robot3.png",
            "motion": {"type": "bounce", "speed" : 100.0},
            "direction" : [1.0, -1.0, 0],
            "radius" : 50.0
        })");
  entity = model->CreateEntity(entityJson);

  EXPECT_EQ(entity, nullptr) << "Entities missing a position should be null";
}

TEST_F(CreateEntityTest, EntityMissingDirection) {
  json entityJson = json::parse(R"({
            "type" : "robot", 
            "image" : "/assets/sprites/robot3.png",
            "motion": {"type": "bounce", "speed" : 100.0},
            "position" : [100.0, 350.0, 0], 
            "radius" : 50.0
        })");
  entity = model->CreateEntity(entityJson);

  EXPECT_EQ(entity, nullptr) << "Entities missing a direction should be null";
}

TEST_F(CreateEntityTest, EntityMissingRadius) {
  json entityJson = json::parse(R"({
            "type" : "robot", 
            "image" : "/assets/sprites/robot3.png",
            "motion": {"type": "bounce", "speed" : 100.0},
            "position" : [100.0, 350.0, 0], 
            "direction" : [1.0, -1.0, 0]
        })");
  entity = model->CreateEntity(entityJson);

  EXPECT_EQ(entity, nullptr) << "Entities missing a radius should be null";
}

TEST_F(CreateEntityTest, EntityMissingMotion) {
  json entityJson = json::parse(R"({
            "type" : "robot", 
            "image" : "/assets/sprites/robot3.png",
            "position" : [100.0, 350.0, 0], 
            "direction" : [1.0, -1.0, 0],
            "radius" : 50.0
        })");
  entity = model->CreateEntity(entityJson);

  ASSERT_NE(entity, nullptr)
      << "Entities only missing \"motion\" shouldn't be null";

  EntityBase* newEntity = dynamic_cast<EntityBase*>(entity);
  ASSERT_NE(newEntity, nullptr) << "Entity should be castable to EntityBase";
  IMotion* motion = newEntity->GetMotion();
  const std::type_info& motionType = typeid(*motion);

  EXPECT_EQ(motionType, typeid(DefaultMotion))
      << "Entities without a motion should have a Default motion";
}

TEST_F(CreateEntityTest, CreatesRobot) {
  json robotJson = json::parse(R"({
            "type": "robot",
            "image" : "/assets/sprites/robot3.png",
            "motion": {"type": "bounce", "speed" : 100.0},
            "position" : [100.0, 350.0, 0], 
            "direction" : [1.0, -1.0, 0],
            "radius" : 50.0
        })");
  entity = model->CreateEntity(robotJson);

  ASSERT_NE(entity, nullptr) << "Entity should not be null";

  Robot* newEntity = entity->AsType<Robot>();
  EXPECT_NE(newEntity, nullptr) << "Entity should be be a Robot";
}
TEST_F(CreateEntityTest, CreatesBV) {
  json bvJson = json::parse(R"({
            "type": "bv",
            "image" : "/assets/robot_pack/robot_3Dblue.png",
            "motion": {"type": "bounce", "speed" : 100.0},
            "position" : [100.0, 350.0, 0], 
            "direction" : [1.0, -1.0, 0],
            "radius" : 50.0
        })");
  entity = model->CreateEntity(bvJson);

  ASSERT_NE(entity, nullptr) << "Entity should not be null";

  BraitenbergVehicle* newEntity = entity->AsType<BraitenbergVehicle>();
  EXPECT_NE(newEntity, nullptr) << "Entity should be be a BraitenbergVehicle";
}
TEST_F(CreateEntityTest, CreatesLight) {
  json lightJson = json::parse(R"({
            "type": "light",
            "image" : "/assets/sprites/light.png",
            "motion": {"type": "bounce", "speed" : 100.0},
            "position" : [100.0, 350.0, 0], 
            "direction" : [1.0, -1.0, 0],
            "radius" : 50.0
        })");
  entity = model->CreateEntity(lightJson);

  ASSERT_NE(entity, nullptr) << "Entity should not be null";

  Light* newEntity = entity->AsType<Light>();
  EXPECT_NE(newEntity, nullptr) << "Entity should be be a Light";
}
TEST_F(CreateEntityTest, CreatesWater) {
  json waterJson = json::parse(R"({
            "type": "water",
            "image" : "/assets/sprites/water.jpg",
            "motion": {"type": "bounce", "speed" : 100.0},
            "position" : [100.0, 350.0, 0], 
            "direction" : [1.0, -1.0, 0],
            "radius" : 50.0
        })");
  entity = model->CreateEntity(waterJson);

  ASSERT_NE(entity, nullptr) << "Entity should not be null";

  Water* newEntity = entity->AsType<Water>();
  EXPECT_NE(newEntity, nullptr) << "Entity should be be a Water entity";
}

TEST_F(CreateEntityTest, CreatesEnergy) {
  json energyJson = json::parse(R"({
            "type": "energy",
            "image" : "/assets/sprites/energy.png",
            "motion": {"type": "bounce", "speed" : 100.0},
            "position" : [100.0, 350.0, 0], 
            "direction" : [1.0, -1.0, 0],
            "radius" : 50.0
        })");
  entity = model->CreateEntity(energyJson);

  ASSERT_NE(entity, nullptr) << "Entity should not be null";

  Energy* newEntity = entity->AsType<Energy>();
  EXPECT_NE(newEntity, nullptr) << "Entity should be be an Energy entity";
}

TEST_F(CreateEntityTest, CreatesPredatorNoDisguise) {
  json predatorJson = json::parse(R"({
            "type": "predator",
            "image" : "/assets/sprites/robot4.png",
            "motion": {"type": "bounce", "speed" : 100.0},
            "position" : [100.0, 350.0, 0], 
            "direction" : [1.0, -1.0, 0],
            "radius" : 50.0
        })");
  entity = model->CreateEntity(predatorJson);

  ASSERT_NE(entity, nullptr) << "Entity should not be null";

  Predator* newEntity = entity->AsType<Predator>();
  EXPECT_NE(newEntity, nullptr) << "Entity should be be a Predator";
}

TEST_F(CreateEntityTest, CreatesPredatorEnergyDisguise) {
  json predatorJson = json::parse(R"({
            "type": "predator",
            "image" : "/assets/sprites/robot4.png",
            "disguise": {"type": "energy"},
            "motion": {"type": "bounce", "speed" : 100.0},
            "position" : [100.0, 350.0, 0], 
            "direction" : [1.0, -1.0, 0],
            "radius" : 50.0
        })");
  entity = model->CreateEntity(predatorJson);

  ASSERT_NE(entity, nullptr) << "Entity should not be null";

  Predator* newEntity = dynamic_cast<Predator*>(entity);

  EXPECT_NE(newEntity, nullptr) << "Entity should be be a Predator";
  EXPECT_EQ(newEntity->IsDisguised(), true) << "Predator should be disguised";
  EXPECT_EQ(newEntity->IsType<Energy>(), true)
      << "Predator should be disguised as Energy";
}

TEST_F(CreateEntityTest, CreatesPredatorLightDisguise) {
  json predatorJson = json::parse(R"({
            "type": "predator",
            "image" : "/assets/sprites/robot4.png",
            "disguise": {"type": "light"},
            "motion": {"type": "bounce", "speed" : 100.0},
            "position" : [100.0, 350.0, 0], 
            "direction" : [1.0, -1.0, 0],
            "radius" : 50.0
        })");
  entity = model->CreateEntity(predatorJson);

  ASSERT_NE(entity, nullptr) << "Entity should not be null";

  Predator* newEntity = dynamic_cast<Predator*>(entity);

  EXPECT_NE(newEntity, nullptr) << "Entity should be be a Predator";
  EXPECT_EQ(newEntity->IsDisguised(), true) << "Predator should be disguised";
  EXPECT_EQ(newEntity->IsType<Light>(), true)
      << "Predator should be disguised as Light";
}

TEST_F(CreateEntityTest, CreatesPredatorRobotDisguise) {
  json predatorJson = json::parse(R"({
            "type": "predator",
            "image" : "/assets/sprites/robot4.png",
            "disguise": {"type": "robot"},
            "motion": {"type": "bounce", "speed" : 100.0},
            "position" : [100.0, 350.0, 0], 
            "direction" : [1.0, -1.0, 0],
            "radius" : 50.0
        })");
  entity = model->CreateEntity(predatorJson);

  ASSERT_NE(entity, nullptr) << "Entity should not be null";

  Predator* newEntity = dynamic_cast<Predator*>(entity);

  EXPECT_NE(newEntity, nullptr) << "Entity should be be a Predator";
  EXPECT_EQ(newEntity->IsDisguised(), true) << "Predator should be disguised";
  EXPECT_EQ(newEntity->IsType<Robot>(), true)
      << "Predator should be disguised as Robot";
}

TEST_F(CreateEntityTest, CreatesPredatorBVDisguise) {
  json predatorJson = json::parse(R"({
            "type": "predator",
            "image" : "/assets/sprites/robot4.png",
            "disguise": {"type": "bv"},
            "motion": {"type": "bounce", "speed" : 100.0},
            "position" : [100.0, 350.0, 0], 
            "direction" : [1.0, -1.0, 0],
            "radius" : 50.0
        })");
  entity = model->CreateEntity(predatorJson);

  ASSERT_NE(entity, nullptr) << "Entity should not be null";

  Predator* newEntity = dynamic_cast<Predator*>(entity);

  EXPECT_NE(newEntity, nullptr) << "Entity should be be a Predator";
  EXPECT_EQ(newEntity->IsDisguised(), true) << "Predator should be disguised";
  EXPECT_EQ(newEntity->IsType<BraitenbergVehicle>(), true)
      << "Predator should be disguised as BraitenbergVehicle";
}