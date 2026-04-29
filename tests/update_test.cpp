#include "gtest/gtest.h"
#include "sim/SimulationModel.h"
#include "sim/entities/EntityBase.h"
#include "sim/entities/Robot.h"
#include "sim/motions/DefaultMotion.h"

class UpdateTest : public ::testing::Test {
 public:
  void SetUp() { model = new SimulationModel(); }

  void TearDown() { delete model; }

 protected:
  ISimulationModel* model;
};

class TestEntity : public EntityBase {
 public:
  bool wasUpdated = false;

  TestEntity(Vector3 pos, Vector3 dir, double radius, IMotion* motion)
      : EntityBase(pos, dir, radius, motion) {}

  void Update(double dt) override {
    wasUpdated = true;
    EntityBase::Update(dt);
  }
};

TEST_F(UpdateTest, CallsEntity) {
  TestEntity* entity1 = new TestEntity(Vector3(300, 300, 0), Vector3(1, 1, 0),
                                       10, new DefaultMotion());

  model->AddEntity(entity1);
  model->Update(0.1);
  EXPECT_TRUE(entity1->wasUpdated) << "The entity must be updated";
}

TEST_F(UpdateTest, RemovesDestroyedRobot) {
  SimulationModel* sim = static_cast<SimulationModel*>(model);

  Robot* r = new Robot(Vector3(0, 0, 0), Vector3(1, 0, 0), 10,
                       new DefaultMotion(), 100.0, sim);

  r->SetDestroyed(true);
  model->AddEntity(r);
  model->Update(0.1);
  EXPECT_EQ(model->GetEntities().size(), 0)
      << "No entities should remain after the robot is destroyed";
}

TEST_F(UpdateTest, KeepsAliveRobot) {
  SimulationModel* sim = static_cast<SimulationModel*>(model);

  Robot* r = new Robot(Vector3(0, 0, 0), Vector3(1, 0, 0), 10,
                       new DefaultMotion(), 100.0, sim);

  r->SetDestroyed(false);
  model->AddEntity(r);
  model->Update(0.1);
  EXPECT_EQ(model->GetEntities().size(), 1) << "The robot should remain alive";
}
