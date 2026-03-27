#include "sim/SimulationModel.h"

#include <iostream>
#include <vector>

#include "sim/Vector3.h"
#include "sim/entities/Robot.h"
#include "sim/entities/Braitenberg.h"
#include "sim/entities/Keyboard.h"
#include "sim/entities/Light.h"
#include "sim/entities/Energy.h"

#include "sim/motions/IMotion.h"
#include "sim/motions/FearMotion.h"
#include "sim/motions/KeyboardMotion.h"
#include "sim/motions/DefaultMotion.h"
#include "sim/motions/DifferentialDriveMotion.h"
#include "sim/motions/BounceMotion.h"
#include "sim/motions/BackAndForthMotion.h"
#include "sim/motions/AroundMotion.h"
#include "sim/motions/CompositeMotion.h"
#include "sim/motions/InverseWeightedMotion.h"
#include "sim/motions/BraitenbergMotion.h"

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

double extractSpeed(const json& motionjson) {
  if (motionjson.contains("speed")) {
    return motionjson["speed"];
  }
  std::cout << "Speed is a required parameter missing from motionjson" << std::endl;
  return 0.0;
}

IMotion* SimulationModel::CreateMotionAux(Vector3 pos, Vector3 dir, double radius, const json& motionjson) const {
  std::string type = motionjson.contains("type") ? motionjson["type"] : "default";
  
  if (type == "braitenberg_behavior") {
    if (motionjson.contains("behavior") && motionjson.contains("target") && motionjson.contains("maxSpeed")) {
      return new BraitenbergMotion(
        radius,
        width,
        height,
        pos,
        dir,
        motionjson["behavior"],
        motionjson["target"],
        motionjson["maxSpeed"],
        extractSpeed(motionjson),
        this
      );
    }
  } else if (type == "around") {
    if(motionjson.contains("center") && motionjson.contains("radius")) {
      json centerJson = motionjson["center"];
      Vector3 center = Vector3(centerJson[0],
                       centerJson[1],
                       centerJson[2]);
      return new AroundMotion(center, motionjson["radius"], extractSpeed(motionjson));
    }
  } else if (type == "back_and_forth") {
    if(motionjson.contains("points")) {
      json points = motionjson["points"];
      Vector3 p1 = Vector3(points[0][0],
                   points[0][1],
                   points[0][2]);

      Vector3 p2 = Vector3(points[1][0],
                   points[1][1],
                   points[1][2]);

      return new BackAndForthMotion(p1, p2, extractSpeed(motionjson));
    }
  } else if (type == "bounce" || type == "simple") {
    return new BounceMotion(radius, width, height, dir, extractSpeed(motionjson));
  } else if (type == "composite" || type == "inverse-weighted") {
    std::cout << "Here's the composite motion" << std::endl;
    std::vector<IMotion*> motions;
    if (motionjson.contains("children")) {
      for (const json& child : motionjson["children"]) {
        motions.push_back(CreateMotionAux(pos, dir, radius, child));
      }
    }

    // std::cout << "Your size is " << motions.size() << std::endl;
    // for (auto motion : motions) {
    //   std::cout << motion->GetSpeed() << std::endl;
    // }

    if (type == "composite") {
      return new CompositeMotion(motions);
    } else if (type == "inverse-weighted") {
      return new InverseWeightedMotion(motions);
    }
  } else if (type == "default") {
    return new DefaultMotion();
  } else if (type == "differential_drive") {
    return new DifferentialDriveMotion(radius, pos, dir, extractSpeed(motionjson));
  } else if (type == "keyboard") {
    return new KeyboardMotion(
      width,
      height,
      radius,
      dir,
      extractSpeed(motionjson),
      motionjson["keys"][0],
      motionjson["keys"][1],
      motionjson["keys"][2],
      motionjson["keys"][3],
      &this->input_map
    );
  } else if (type == "love" || type == "aggression" || type == "agression" || type == "fear" || type == "explore") {
    return new BraitenbergMotion(
      radius,
      width,
      height,
      pos,
      dir,
      type,
      "light",
      extractSpeed(motionjson),
      extractSpeed(motionjson),
      this
    );
  }

  return new DefaultMotion();
}

IMotion* SimulationModel::CreateMotion(const json& entityjson) const  {
  if (!entityjson.contains("motion")) {
    return new DefaultMotion();
  }

  const json& motionjson = entityjson["motion"];
  json posjson = entityjson["position"];
  Vector3 pos = Vector3(posjson[0], posjson[1], posjson[2]);
  json dirjson = entityjson["direction"];
  Vector3 dir = Vector3(dirjson[0], dirjson[1], dirjson[2]).Normalized();
  double radius = entityjson["radius"];
  
  return CreateMotionAux(pos, dir, radius, motionjson);
}

IEntity* SimulationModel::CreateEntity(const json& data) const {
  IMotion *motion = CreateMotion(data);

  // There SHOULD always be a position, direction, and radius.
  // But in the case of weird failures check here.
  if (!data.contains("position") || 
      !data.contains("direction") || 
      !data.contains("radius") ||
      !data.contains("type"))
    return nullptr;
  
  std::string type = data["type"];
  double radius = data["radius"];
  json posjson = data["position"];
  json dirjson = data["direction"];
  Vector3 pos = Vector3(posjson[0], posjson[1], posjson[2]);
  Vector3 dir = Vector3(dirjson[0], dirjson[1], dirjson[2]);

  if (type == "robot") {
    return new Robot(pos, dir, radius, motion);
  } else if (type == "bv") {
    return new Braitenberg(pos, dir, radius, motion, this);
  } else if (type == "light") {
    return new Light(pos, dir, radius, motion);
  } else if (type == "energy") {
    return new Energy(pos, dir, radius, motion);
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
