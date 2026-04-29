#include <vector>

#include "gtest/gtest.h"
#include "sim/SimulationModel.h"
#include "sim/entities/EntityBase.h"
#include "sim/entities/Robot.h"
#include "sim/motions/BounceMotion.h"
#include "sim/motions/ChargeLevelMotion.h"
#include "sim/motions/DefaultMotion.h"

class AddEntityTest : public ::testing::Test {
 public:
  void SetUp() {
    model = new SimulationModel();
    entity1 = new EntityBase(Vector3(300, 300, 0), Vector3(1, 1, 0), 10,
                             new DefaultMotion());
    entity2 = new EntityBase(Vector3(100, 400, 0), Vector3(-1, 0, 0), 4,
                             new BounceMotion(4, 400, 500, 100));
    ChargeLevelMotion* chargeLevelMotion = new ChargeLevelMotion(
        std::vector<IMotion*>(
            {new BounceMotion(4, 300, 500, 100), new DefaultMotion()}),
        std::vector<double>({100, 50}), model);
    robot = new Robot(Vector3(-1, -1, 10000), Vector3(10000, -10000, 10000), 2,
                      chargeLevelMotion);
  }

  void TearDown() {
    delete model;
    delete entity1;
    delete entity2;
    delete robot;
  }

 protected:
  SimulationModel* model;
  EntityBase* entity1;
  EntityBase* entity2;
  Robot* robot;
};

TEST_F(AddEntityTest, AddEntityBase) {
  std::vector<IEntity*> entities = model->GetEntities();
  EXPECT_EQ(entities.size(), 0);

  model->AddEntity(entity1);
  entities = model->GetEntities();
  EXPECT_EQ(entities.size(), 1);
  EXPECT_EQ(entities, std::vector<IEntity*>({entity1}));

  model->AddEntity(entity2);
  entities = model->GetEntities();
  EXPECT_EQ(entities.size(), 2);
  EXPECT_EQ(entities, std::vector<IEntity*>({entity1, entity2}));

  model->AddEntity(entity2);
  entities = model->GetEntities();
  EXPECT_EQ(entities.size(), 3);
  EXPECT_EQ(entities, std::vector<IEntity*>({entity1, entity2, entity2}));
}

TEST_F(AddEntityTest, AddRobot) {
  std::vector<IEntity*> entities = model->GetEntities();
  EXPECT_EQ(entities.size(), 0);

  model->AddEntity(robot);
  entities = model->GetEntities();
  EXPECT_EQ(entities.size(), 1);
  EXPECT_EQ(entities, std::vector<IEntity*>({robot}));

  model->AddEntity(entity2);
  entities = model->GetEntities();
  EXPECT_EQ(entities.size(), 2);
  EXPECT_EQ(entities, std::vector<IEntity*>({robot, entity2}));

  model->AddEntity(entity1);
  entities = model->GetEntities();
  EXPECT_EQ(entities.size(), 3);
  EXPECT_EQ(entities, std::vector<IEntity*>({robot, entity2, entity1}));

  model->AddEntity(robot);
  entities = model->GetEntities();
  EXPECT_EQ(entities.size(), 4);
  EXPECT_EQ(entities, std::vector<IEntity*>({robot, entity2, entity1, robot}));
}

#include "gtest/gtest.h"
#include "sim/SimulationModel.h"
using json = nlohmann::json;

class CreateSceneTest : public ::testing::Test {
 public:
  void SetUp() { model = new SimulationModel(); }
  void TearDown() { delete model; }

 protected:
  ISimulationModel* model;
  std::string minimalScene_ = R"({
    "map": "/assets/maps/dunes.png",
    "width": 800,
    "height": 600,
    "entities": [
      {
        "type": "light",
        "image": "/assets/sprites/light.png",
        "motion": {"type": "default"},
        "position": [100.0, 200.0, 0],
        "direction": [1.0, 0.0, 0],
        "speed": 0.0,
        "radius": 30.0
      }
    ]
  })";

  std::string twoEntityScene_ = R"({
    "map": "/assets/maps/dunes.png",
    "width": 1600,
    "height": 800,
    "entities": [
      {
        "type": "bv",
        "image": "/assets/robot_pack/robot_3Dyellow.png",
        "motion": {"type": "braitenberg_behavior", "behavior": "aggression",
                   "target": "light", "speed": 100.0},
        "position": [500.0, 350.0, 0],
        "direction": [-1.0, 0.0, 0],
        "radius": 30.0,
        "capacity": 50.0
      },
      {
        "type": "light",
        "image": "/assets/sprites/light.png",
        "motion": {"type": "default"},
        "position": [400.0, 300.0, 0],
        "direction": [1.0, 0.0, 0],
        "speed": 0.0,
        "radius": 50.0
      }
    ]
  })";

  std::string emptyEntitiesScene_ = R"({
    "map": "/assets/maps/dunes.png",
    "width": 800,
    "height": 600,
    "entities": []
  })";
};

TEST_F(CreateSceneTest, NoEntitiesIsValid) {
  json input = json::parse(emptyEntitiesScene_);
  json result = model->CreateScene(input);

  EXPECT_EQ(result["entities"].size(), 0);
}

TEST_F(CreateSceneTest, NumEntitiesUnchanged) {
  json input = json::parse(twoEntityScene_);
  json result = model->CreateScene(input);

  int EntitiesIn = input["entities"].size();
  int EntitiesOut = model->GetEntities().size();

  EXPECT_EQ(EntitiesIn, EntitiesOut)
      << "The number of entities in the simulation should equal entities "
         "specified in the configuration file";
}

TEST_F(CreateSceneTest, JsonFieldsUnchanged) {
  json input = json::parse(emptyEntitiesScene_);
  json result = model->CreateScene(input);

  std::string map = result["map"].get<std::string>();
  int width = result["width"].get<int>();
  int height = result["height"].get<int>();

  EXPECT_EQ(map, input["map"])
      << "Result JSON map field is different from input";
  EXPECT_EQ(width, input["width"])
      << "Result JSON width field is different from input";
  EXPECT_EQ(height, input["height"])
      << "Result JSON height field is different from input";
}

TEST_F(CreateSceneTest, EntitiesHaveIds) {
  json input = json::parse(minimalScene_);
  json result = model->CreateScene(input);

  ASSERT_TRUE(result["entities"][0].contains("id"))
      << "Returned JSON should have an id field for entities";
  EXPECT_GE(result["entities"][0]["id"].get<int>(), 0)
      << "Entity has an invalid id";
}

TEST_F(CreateSceneTest, EntitiesHaveDifferentIds) {
  json input = json::parse(twoEntityScene_);
  json result = model->CreateScene(input);

  ASSERT_TRUE(result["entities"][0].contains("id"))
      << "Returned JSON should have an id field for entities";

  int id0 = result["entities"][0]["id"].get<int>();
  int id1 = result["entities"][1]["id"].get<int>();

  EXPECT_GE(id0, 0) << "Entity 0 should have a valid id";
  EXPECT_GE(id1, 0) << "Entity 1 should have a valid id";
  EXPECT_NE(id0, id1) << "Resulting ids in JSON shouldn't be equal";
}

TEST_F(CreateSceneTest, NoTypeHasInvalidId) {
  // Entity is missing "type" field
  std::string minimalNoType_ = R"({
    "map": "/assets/maps/dunes.png",
    "width": 800,
    "height": 600,
    "entities": [
      {
        "image": "/assets/sprites/light.png",
        "motion": {"type": "default"},
        "position": [100.0, 200.0, 0],
        "direction": [1.0, 0.0, 0],
        "speed": 0.0,
        "radius": 30.0
      }
    ]
  })";
  json input3 = json::parse(minimalNoType_);
  json result3 = model->CreateScene(input3);
  int id3 = result3["entities"][0]["id"].get<int>();

  EXPECT_EQ(id3, -1) << "Entity without a type should have invalid id";
}

TEST_F(CreateSceneTest, NoDirectionHasInvalidId) {
  // Entity missing "direction" field
  std::string minimalNoDirection_ = R"({
    "map": "/assets/maps/dunes.png",
    "width": 800,
    "height": 600,
    "entities": [
      {
        "type": "light",
        "image": "/assets/sprites/light.png",
        "motion": {"type": "default"},
        "position": [100.0, 200.0, 0],
        "speed": 0.0,
        "radius": 30.0
      }
    ]
  })";
  json input2 = json::parse(minimalNoDirection_);
  json result2 = model->CreateScene(input2);
  int id2 = result2["entities"][0]["id"].get<int>();

  EXPECT_EQ(id2, -1) << "Entity without a direction should have invalid id";
}

TEST_F(CreateSceneTest, NoRadiusHasInvalidId) {
  // Entity missing "radius" field
  std::string minimalNoRadius_ = R"({
      "map": "/assets/maps/dunes.png",
      "width": 800,
      "height": 600,
      "entities": [
        {
          "type": "light",
          "image": "/assets/sprites/light.png",
          "motion": {"type": "default"},
          "position": [100.0, 200.0, 0],
          "direction": [1.0, 0.0, 0],
          "speed": 0.0
        }
      ]
    })";
  json input1 = json::parse(minimalNoRadius_);
  json result1 = model->CreateScene(input1);
  int id1 = result1["entities"][0]["id"].get<int>();

  EXPECT_EQ(id1, -1) << "Entity without a radius should have invalid id";
}

TEST_F(CreateSceneTest, NoPositionHasInvalidId) {
  // Entity missing "position" JSON field
  std::string minimalNoPosition_ = R"({
      "map": "/assets/maps/dunes.png",
      "width": 800,
      "height": 600,
      "entities": [
        {
          "type": "light",
          "image": "/assets/sprites/light.png",
          "motion": {"type": "default"},
          "direction": [1.0, 0.0, 0],
          "speed": 0.0,
          "radius": 30.0
        }
      ]
    })";
  json input = json::parse(minimalNoPosition_);
  json result = model->CreateScene(input);
  int id = result["entities"][0]["id"].get<int>();

  EXPECT_EQ(id, -1) << "Entity without a position should have invalid id";
}

#include <iostream>
#include <vector>

#include "gtest/gtest.h"
#include "sim/SimulationModel.h"
#include "sim/entities/EntityBase.h"
#include "sim/entities/Robot.h"
#include "sim/motions/BounceMotion.h"
#include "sim/motions/ChargeLevelMotion.h"
#include "sim/motions/DefaultMotion.h"

class GetEntitiesTest : public ::testing::Test {
 public:
  void SetUp() {
    std::string robotData =
        "{\"type\" : \"robot\", \"image\" : "
        "\"/assets/robot_pack/robot_red.png\",\"motion\": {\"type\":"
        "\"bounce\", "
        "\"speed\" : 100.0},\"position\" : [300.0, 100.0, 0], \"direction\" : "
        "[1.0, 1.0, 0], \"speed\": 100.0, \"radius\" : 30.0, \"capacity\": "
        "100.0}";
    data = json::parse(robotData);

    model = new SimulationModel();
    entity1 = new EntityBase(Vector3(300, 300, 0), Vector3(1, 1, 0), 10,
                             new DefaultMotion());
    entity2 = new EntityBase(Vector3(100, 400, 0), Vector3(-1, 0, 0), 4,
                             new BounceMotion(4, 400, 500, 100));
    ChargeLevelMotion* chargeLevelMotion = new ChargeLevelMotion(
        std::vector<IMotion*>(
            {new BounceMotion(4, 300, 500, 100), new DefaultMotion()}),
        std::vector<double>({100, 50}), model);
    robot = new Robot(Vector3(-1, -1, 10000), Vector3(10000, -10000, 10000), 2,
                      chargeLevelMotion);
    iEntity = static_cast<IEntity*>(entity1);
  }

  void TearDown() {
    delete model;
    delete entity1;
    delete entity2;
    delete robot;
  }

 protected:
  SimulationModel* model;
  EntityBase* entity1;
  EntityBase* entity2;
  IEntity* iEntity;
  Robot* robot;
  json data;
};

TEST_F(GetEntitiesTest, EmptyTest) {
  EXPECT_EQ(model->GetEntities(), std::vector<IEntity*>());
}

TEST_F(GetEntitiesTest, EntityPersistence) {
  model->AddEntity(entity1);
  EXPECT_EQ(model->GetEntities(), std::vector<IEntity*>({entity1}));

  // Do stuff, entity1 should remain
  model->CreateEntity(data);
  EXPECT_EQ(model->GetEntities(), std::vector<IEntity*>({entity1}))
      << "Creating an entity shouldn't remove other entities";

  model->HandleEvent("", data);
  EXPECT_EQ(model->GetEntities(), std::vector<IEntity*>({entity1}))
      << "Handling an event shouldn't remove any entities";

  model->Update(1000000000);
  model->Update(1000000000);
  model->Update(1000000000);
  EXPECT_EQ(model->GetEntities(), std::vector<IEntity*>({entity1}))
      << "Model updates shouldn't remove entities";

  model->RemoveEntity(entity2);
  EXPECT_EQ(model->GetEntities(), std::vector<IEntity*>({entity1}))
      << "Removing an entity removes different entities";
}

TEST_F(GetEntitiesTest, CreatedEntityPersistence) {
  model->AddEntity(entity1);

  IEntity* created = model->CreateEntity(data);
  model->AddEntity(created);
  EXPECT_EQ(model->GetEntities(), std::vector<IEntity*>({entity1, created}));

  for (int i = 0; i < 100; i++) {
    model->Update(1000);
  }
  EXPECT_EQ(model->GetEntities(), std::vector<IEntity*>({entity1, created}));
}

#include <iostream>
#include <vector>

#include "gtest/gtest.h"
#include "sim/SimulationModel.h"
#include "sim/entities/EntityBase.h"
#include "sim/entities/Robot.h"
#include "sim/motions/BounceMotion.h"
#include "sim/motions/ChargeLevelMotion.h"
#include "sim/motions/DefaultMotion.h"

class RemoveEntityTest : public ::testing::Test {
 public:
  void SetUp() {
    model = new SimulationModel();
    entity1 = new EntityBase(Vector3(300, 300, 0), Vector3(1, 1, 0), 10,
                             new DefaultMotion());
    entity2 = new EntityBase(Vector3(100, 400, 0), Vector3(-1, 0, 0), 4,
                             new BounceMotion(4, 400, 500, 100));
    ChargeLevelMotion* chargeLevelMotion = new ChargeLevelMotion(
        std::vector<IMotion*>(
            {new BounceMotion(4, 300, 500, 100), new DefaultMotion()}),
        std::vector<double>({100, 50}), model);
    robot = new Robot(Vector3(-1, -1, 10000), Vector3(10000, -10000, 10000), 2,
                      chargeLevelMotion);
    iEntity = static_cast<IEntity*>(entity1);
  }

  void TearDown() {
    delete model;
    delete entity1;
    delete entity2;
    delete robot;
  }

 protected:
  SimulationModel* model;
  EntityBase* entity1;
  EntityBase* entity2;
  IEntity* iEntity;
  Robot* robot;
};

TEST_F(RemoveEntityTest, Remove1) {
  std::vector<IEntity*> entities = model->GetEntities();
  EXPECT_EQ(entities, std::vector<IEntity*>()) << "Should be empty to start";

  model->AddEntity(entity1);
  entities = model->GetEntities();
  EXPECT_EQ(entities, std::vector<IEntity*>({entity1}))
      << "Adding one entity fails";

  model->RemoveEntity(entity1);
  entities = model->GetEntities();
  EXPECT_EQ(entities, std::vector<IEntity*>()) << "Removing one entity fails";
}

TEST_F(RemoveEntityTest, RemoveNonExistent) {
  std::vector<IEntity*> entities = model->GetEntities();
  EXPECT_EQ(entities, std::vector<IEntity*>()) << "Should be empty to start";

  model->AddEntity(entity1);
  entities = model->GetEntities();
  EXPECT_EQ(entities, std::vector<IEntity*>({entity1}))
      << "Adding one entity fails";

  model->RemoveEntity(entity1);
  entities = model->GetEntities();
  EXPECT_EQ(entities, std::vector<IEntity*>()) << "Removing one entity fails";

  model->RemoveEntity(entity1);
  entities = model->GetEntities();
  EXPECT_EQ(entities, std::vector<IEntity*>())
      << "Removing nonexistent entity fails";
}

TEST_F(RemoveEntityTest, RemoveDifferentTypes) {
  std::vector<IEntity*> entities = model->GetEntities();
  EXPECT_EQ(entities, std::vector<IEntity*>());

  model->AddEntity(entity1);
  model->AddEntity(entity2);
  model->AddEntity(iEntity);
  model->AddEntity(robot);
  model->AddEntity(entity2);

  entities = model->GetEntities();
  EXPECT_EQ(entities,
            std::vector<IEntity*>({entity1, entity2, iEntity, robot, entity2}));

  model->RemoveEntity(entity2);
  entities = model->GetEntities();
  EXPECT_EQ(entities,
            std::vector<IEntity*>({entity1, iEntity, robot, entity2}));

  model->RemoveEntity(entity2);
  entities = model->GetEntities();
  EXPECT_EQ(entities, std::vector<IEntity*>({entity1, iEntity, robot}));

  model->RemoveEntity(iEntity);
  entities = model->GetEntities();
  EXPECT_EQ(entities, std::vector<IEntity*>({entity1, robot}));

  model->RemoveEntity(entity1);
  entities = model->GetEntities();
  EXPECT_EQ(entities, std::vector<IEntity*>({robot}));

  model->RemoveEntity(robot);
  entities = model->GetEntities();
  EXPECT_EQ(entities, std::vector<IEntity*>());
}
