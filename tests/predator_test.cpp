#include "gtest/gtest.h"
#include "sim/entities/Energy.h"
#include "sim/entities/Predator.h"
#include "sim/entities/Robot.h"
#include "sim/motions/DefaultMotion.h"

class PredatorTest : public ::testing::Test {
 public:
  void SetUp() {
    predator = new Predator(
      Vector3(0, 0, 0),
      Vector3(1, 0, 0),
      10.0,
      new DefaultMotion(),
      50.0,
      nullptr
    );
    prey = new Robot(
      Vector3(0, 0, 0),
      Vector3(1, 0, 0),
      10.0,
      new DefaultMotion(),
      30.0,
      nullptr
    );
  }

  void TearDown() {
    delete prey;
    delete predator;
  }

 protected:
  Predator* predator;
  Robot* prey;
};

TEST_F(PredatorTest, BasicTests) {
  EXPECT_TRUE(predator->IsType<Predator>());
  EXPECT_EQ(50.0, predator->GetCharge());
  EXPECT_EQ(50.0, predator->GetCapacity());
}

TEST_F(PredatorTest, DisguiseAndRevealTests) {
  predator->Disguise<Energy>();

  EXPECT_TRUE(predator->IsDisguised());
  EXPECT_TRUE(predator->IsType<Energy>());

  predator->RevealPredator();

  EXPECT_FALSE(predator->IsDisguised());
  EXPECT_TRUE(predator->IsType<Predator>());
}

TEST_F(PredatorTest, StealsEnergyTests) {
  predator->StealEnergy(prey, 0.5);

  EXPECT_EQ(20.0, prey->GetCharge());
  EXPECT_EQ(60.0, predator->GetCharge());
}
