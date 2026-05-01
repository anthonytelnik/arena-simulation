#include <gtest/gtest.h>

#include <iostream>
#include <vector>

#include "sim/SimulationModel.h"
#include "sim/entities/BraitenbergVehicle.h"
#include "sim/entities/Sensor.h"
#include "sim/motions/BraitenbergMotion.h"

class BraitenbergMotionTest : public ::testing::Test {
 public:
  BraitenbergVehicle* createEntityHelper(json data) {
    IEntity* entity = model->CreateEntity(data);
    BraitenbergVehicle* bv = entity->AsType<BraitenbergVehicle>();
    if (bv == nullptr) {
      std::cout << "That's not a bv" << std::endl;
      return nullptr;
    };
    model->AddEntity(bv);
    return bv;
  }

  void SetUp() {
    model = new SimulationModel();
    model->CreateScene(json::parse(R"({
      "map" : "/assets/maps/dunes.png",
      "width" : 800,
      "height" : 600,
      "entities" : []
    })"));
    json loveJson = json::parse(R"({
      "type" : "bv", 
      "image" : "/assets/robot_pack/robot_3Dred.png",
      "motion": {"type": "love", "speed" : 100.0},
      "position" : [100.0, 400.0, 0], 
      "direction" : [1.0, 0.0, 0],
      "radius" : 30.0
    })");
    json exploreJson = json::parse(R"({
      "type" : "bv",
      "image" : "/assets/robot_pack/robot_3Dgreen.png",
      "motion": {"type": "explore", "speed" : 100.0},
      "position" : [100.0, 200.0, 0],
      "direction" : [1.0, 0.0, 0],
      "radius" : 30.0
    })");
    json fearJson = json::parse(R"({
      "type" : "bv",
      "image" : "/assets/robot_pack/robot_3Dblue.png",
      "motion": {"type": "fear", "speed" : 100.0},
      "position" : [500.0, 250.0, 0],
      "direction" : [-1.0, 0.0, 0],
      "radius" : 30.0
    })");
    json agressionJson = json::parse(R"({
      "type" : "bv",
      "image" : "/assets/robot_pack/robot_3Dyellow.png",
      "motion": {"type": "agression", "speed" : 100.0},
      "position" : [500.0, 350.0, 0],
      "direction" : [-1.0, 0.0, 0],
      "radius" : 30.0
    })");

    love = createEntityHelper(loveJson);
    explore = createEntityHelper(exploreJson);
    fear = createEntityHelper(fearJson);
    agression = createEntityHelper(agressionJson);
  }

  void TearDown() {
    delete model;
    delete love;
    delete explore;
    delete fear;
    delete agression;
  }

 protected:
  SimulationModel* model;
  BraitenbergVehicle* love;
  BraitenbergVehicle* explore;
  BraitenbergVehicle* fear;
  BraitenbergVehicle* agression;
};

TEST_F(BraitenbergMotionTest, StaticLight) {
  json lightJson = json::parse(R"({
      "type" : "light", 
      "image" : "/assets/sprites/light.png",
      "motion": {"type": "default"},
      "position" : [400.0, 300.0, 0], 
      "direction" : [1.0, 0.0, 0], 
      "speed": 0.0, 
      "radius" : 50.0
    })");

  Light* light = dynamic_cast<Light*>(model->CreateEntity(lightJson));
  model->AddEntity(light);

  EXPECT_EQ(1, 1);
  model->Update(0);
  EXPECT_EQ(love->GetPosition()[0], 100)
      << "initial positions, not created correctly?";
  EXPECT_EQ(love->GetPosition()[1], 400);
  EXPECT_EQ(love->GetPosition()[2], 0);

  EXPECT_EQ(explore->GetPosition()[0], 100)
      << "initial positions, not created correctly?";
  EXPECT_EQ(explore->GetPosition()[1], 200);
  EXPECT_EQ(explore->GetPosition()[2], 0);

  EXPECT_EQ(fear->GetPosition()[0], 500)
      << "initial positions, not created correctly?";
  EXPECT_EQ(fear->GetPosition()[1], 250);
  EXPECT_EQ(fear->GetPosition()[2], 0);

  EXPECT_EQ(agression->GetPosition()[0], 500)
      << "initial positions, not created correctly?";
  EXPECT_EQ(agression->GetPosition()[1], 350);
  EXPECT_EQ(agression->GetPosition()[2], 0);

  for (int i = 0; i < 60 * 10; i++) {
    // 60 fps for 10 seconds
    model->Update(1 / 60);
  }

  EXPECT_EQ(model->GetEntities(),
            std::vector<IEntity*>({love, explore, fear, agression, light}));

  EXPECT_NE(love->GetPosition()[0], 100)
      << "Love should move from initial position";
  EXPECT_NE(love->GetPosition()[1], 400);

  // EXPECT_NE(explore->GetPosition()[0], 100)
  //     << "Explore should move from initial position";
  // EXPECT_NE(explore->GetPosition()[1], 200);

  // EXPECT_NE(fear->GetPosition()[0], 500)
  //     << "Fear should move from initial position";
  // EXPECT_NE(fear->GetPosition()[1], 250);

  // EXPECT_NE(agression->GetPosition()[0], 500)
  //     << "Agression should move from initial position";
  // EXPECT_NE(agression->GetPosition()[1], 350);

  // EXPECT_NEAR(love->GetPosition()[0], light->GetPosition()[0], 100)
  //     << "Love should go towards the light";
  // EXPECT_NEAR(love->GetPosition()[1], light->GetPosition()[1], 100)
  //     << "Love should go towards the light";

  delete light;
}