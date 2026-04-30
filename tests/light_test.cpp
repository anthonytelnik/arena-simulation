#include "gtest/gtest.h"
#include "sim/entities/Light.h"
#include "sim/entities/EntityBase.h"
#include "sim/motions/DefaultMotion.h"

class LightTest: public ::testing::Test {
  public:
    void SetUp() {
      light = new Light(
        Vector3(0, 0, 0),
        Vector3(1, 0, 0),
        1.0,
        new DefaultMotion()
      );
    }
    void TearDown() {
      delete light;
    }
 protected:
  Light* light;
};

TEST_F(LightTest, GetIntensityTest) {
  double ret = light->GetIntensity();
  EXPECT_EQ(100, ret);
}

TEST_F(LightTest, BasicTests) {
  EXPECT_TRUE(light->IsType<Light>());
  EXPECT_EQ(1.0, light->GetRadius());
  EXPECT_EQ(0.0, light->GetSpeed());
}
