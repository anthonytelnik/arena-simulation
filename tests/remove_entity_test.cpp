#include <vector>

#include "gtest/gtest.h"
#include "sim/SimulationModel.h"

class RemoveEntityTest : public ::testing::Test {
 public:
  void SetUp() { model = new SimulationModel(); }

  void TearDown() { delete model; }

 protected:
  ISimulationModel* model;
};

TEST_F(RemoveEntityTest, AddIEntity) {
  std::vector<IEntity*> entities = model->GetEntities();
  EXPECT_EQ(entities.size(), 0);
}