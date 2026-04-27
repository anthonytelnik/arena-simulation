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