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