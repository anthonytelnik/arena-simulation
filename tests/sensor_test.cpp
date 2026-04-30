#include "gtest/gtest.h"
#include "sim/SimulationModel.h"
#include "sim/entities/Light.h"
#include "sim/entities/Sensor.h"
#include "sim/motions/DefaultMotion.h"

class SensorTest : public ::testing::Test {
 public:
  void SetUp() {
    model = new SimulationModel();
    sensor = new Sensor(model, 'l');
  }

  void TearDown() {
    delete sensor;
    delete model;
  }

 protected:
  SimulationModel* model;
  Sensor* sensor;
};

TEST_F(SensorTest, GetReadingTest) {
  Light* light = new Light(
      Vector3(10, 0, 0),
      Vector3(1, 0, 0),
      1.0,
      new DefaultMotion());
  model->AddEntity(light);

  double reading = sensor->GetReading<Light>(Vector3(0, 0, 0), Vector3(1, 0, 0), 1.0);

  // should be more than the base becuase there are entities
  EXPECT_GE(reading, 0.01);

  delete light;
}

TEST_F(SensorTest, GetReadingTestBad) {
  double reading = sensor->GetReading<Light>(Vector3(0, 0, 0), Vector3(1, 0, 0), 1.0);

  EXPECT_EQ(reading, 0.01);
}
