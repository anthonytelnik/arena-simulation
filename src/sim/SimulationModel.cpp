#include "sim/SimulationModel.h"

#include <iostream>

#include "sim/entities/Robot.h"
#include "sim/entities/Braitenberg.h"
#include "sim/entities/Keyboard.h"
#include "sim/entities/Light.h"
#include "sim/entities/Energy.h"


SimulationModel::SimulationModel() {}

SimulationModel::~SimulationModel() {}

json SimulationModel::CreateScene(const json& data) {
  json returnVal = data;

  width = returnVal["width"];
  height = returnVal["height"];
  json& entities = returnVal["entities"];
  for (int i = 0; i < entities.size(); i++) {
    IEntity* entity = CreateEntity(entities[i]);
    int id = -1;
    if (entity) {
      AddEntity(entity);
      id = entity->GetId();
    }
    entities[i]["id"] = id;
  }

  return returnVal;
}

void SimulationModel::Update(double dt) {
  for (int i = 0; i < GetEntities().size(); i++) {
    IEntity* entity = GetEntities()[i];
    entity->Update(dt);
  }
}

IEntity* SimulationModel::CreateEntity(const json& data) const {
  if (data["type"] == "robot") {
    json pos = data["position"];
    json dir = data["direction"];

      if (data.contains("motion") && data["motion"].contains("type") &&
          data["motion"]["type"] == "keyboard") {
      return new KeyboardRobot(Vector3(pos[0], pos[1], pos[2]),
        Vector3(dir[0], dir[1], dir[2]).Normalized(),
        data["radius"], width, height,
        data["motion"],
        &this->input_map
      );
    } else {
      return new Robot(Vector3(pos[0], pos[1], pos[2]),
        Vector3(dir[0], dir[1], dir[2]).Normalized(),
        data["radius"], width, height, data["capacity"],
        data["motion"], this
      );
    }
  }

  else if (data["type"] == "bv") {
    json pos = data["position"];
    json dir = data["direction"];
    
    return new Braitenberg(Vector3(pos[0], pos[1], pos[2]),
                          Vector3(dir[0], dir[1], dir[2]).Normalized(),
                          data["radius"], width, height, data["capacity"], data["motion"], this);
  }
  
  else if (data["type"] == "light") {
    json pos = data["position"];
    json dir = data["direction"];
    return new Light(Vector3(pos[0], pos[1], pos[2]), Vector3(dir[0], dir[1], dir[2]),
                      data["radius"],
                      data["motion"]);
  }

  else if (data["type"] == "energy") {
    json pos = data["position"];
    json dir = data["direction"];
    return new Energy(Vector3(pos[0], pos[1], pos[2]), Vector3(dir[0], dir[1], dir[2]),
                      data["radius"],
                      data["motion"]);
  }

  return nullptr;
}

void SimulationModel::AddEntity(IEntity* entity) { entities.push_back(entity); }

void SimulationModel::HandleEvent(const std::string& event, const json& data) {
  // see input_map explanation in SimulationModel.h
  if (event == "KeyUp") {
    input_map[data["key"]] = false;
  } else if (event == "KeyDown") {
    input_map[data["key"]] = true;
  }
}
