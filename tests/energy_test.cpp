#include "gtest/gtest.h"
#include "sim/entities/Energy.h"
#include "sim/motions/DefaultMotion.h"

class EnergyTest : public ::testing::Test {
 public:
  void SetUp() {
    energy = new Energy(
      Vector3(0, 0, 0),
      Vector3(1, 0, 0),
      5.0,
      new DefaultMotion()
    );
  }

  void TearDown() { delete energy; }

 protected:
  Energy* energy;
};

TEST_F(EnergyTest, BasicTests) {
  EXPECT_TRUE(energy->IsType<Energy>());
  EXPECT_EQ(5.0, energy->GetRadius());
  EXPECT_EQ(0.0, energy->GetSpeed());
}

TEST_F(EnergyTest, GetIntensityTest) {
  EXPECT_EQ(20.0, energy->GetIntensity());
}

TEST_F(EnergyTest, GetRechargeTests) {
  EXPECT_EQ(10.0, energy->GetRechargeAtPosition(Vector3(3, 4, 0), 0.5));
  EXPECT_EQ(0.0, energy->GetRechargeAtPosition(Vector3(6, 0, 0), 0.5));
}
