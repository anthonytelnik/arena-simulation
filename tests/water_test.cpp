#include "gtest/gtest.h"
#include "sim/entities/Water.h"
#include "sim/entities/EntityBase.h"
#include "sim/motions/DefaultMotion.h"

class WaterTest: public ::testing::Test {
  public:
    void SetUp() {
      water = new Water(
        Vector3(0, 0, 0),
        Vector3(0, 0, 0),
        1.0,
        new DefaultMotion()
      );
    }
    void TearDown() {
      delete water;
    }
 protected:
  Water* water;
};

TEST_F(WaterTest, BasicTests) {
  EXPECT_TRUE(water->IsType<Water>());
  EXPECT_EQ(1.0, water->GetRadius());
  EXPECT_EQ(0.0, water->GetSpeed());
}

TEST_F(WaterTest, GetDrainTest) {
  double ret = water->GetDrainAtPosition(Vector3(0, 0, 0), 10.0, 0.1);
  EXPECT_EQ(0.1, ret);
}

TEST_F(WaterTest, GetDrainTestBad) {
  double ret = water->GetDrainAtPosition(Vector3(100, 100, 100), 10.0, 0.1);
  EXPECT_EQ(0.0, ret);
}
