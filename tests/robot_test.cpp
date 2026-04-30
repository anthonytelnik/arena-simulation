#include "gtest/gtest.h"
#include "sim/entities/Robot.h"
#include "sim/motions/DefaultMotion.h"

class RobotTest : public ::testing::Test {
 public:
  void SetUp() {
    robot = new Robot(
        Vector3(0, 0, 0),
        Vector3(1, 0, 0),
        50.0,
        new DefaultMotion(),
        80.0
    );
  }

  void TearDown() { delete robot; }

 protected:
  Robot* robot;
};

TEST_F(RobotTest, BasicTests) {
  EXPECT_TRUE(robot->IsType<Robot>());
  EXPECT_EQ(80.0, robot->GetCharge());
  EXPECT_EQ(80.0, robot->GetCapacity());
  EXPECT_FALSE(robot->IsDestroyed());
}

TEST_F(RobotTest, StateTests) {
  robot->SetCharge(25.0);
  robot->SetDestroyed(true);

  EXPECT_EQ(25.0, robot->GetCharge());
  EXPECT_TRUE(robot->IsDestroyed());
}

TEST_F(RobotTest, UpdateTests) {
  robot->SetCharge(0.0);

  robot->Update(1.0);

  EXPECT_EQ(0.0, robot->GetCharge());
}
