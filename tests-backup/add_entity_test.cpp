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