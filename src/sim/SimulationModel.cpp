#include "sim/SimulationModel.h"

#include <iostream>
#include <vector>

#include "sim/Vector3.h"
#include "sim/entities/BraitenbergVehicle.h"
#include "sim/entities/Energy.h"
#include "sim/entities/Light.h"
#include "sim/entities/Predator.h"
#include "sim/entities/Robot.h"
#include "sim/entities/Water.h"
#include "sim/motions/AroundMotion.h"
#include "sim/motions/BackAndForthMotion.h"
#include "sim/motions/BounceMotion.h"
#include "sim/motions/BraitenbergMotion.h"
#include "sim/motions/ChargeLevelMotion.h"
#include "sim/motions/CompositeMotion.h"
#include "sim/motions/DefaultMotion.h"
#include "sim/motions/DifferentialDriveMotion.h"
#include "sim/motions/IMotion.h"
#include "sim/motions/InverseWeightedMotion.h"
#include "sim/motions/KeyboardMotion.h"
#include "sim/motions/PercentMotion.h"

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

    // If the entity is a robot and has been destroyed, remove it.
    const std::type_info& entityType = entity->GetType();
    if (entityType == typeid(Robot) ||
        entityType == typeid(BraitenbergVehicle) ||
        entityType == typeid(Predator)) {
      Robot* robot = dynamic_cast<Robot*>(GetEntities()[i]);
      if (robot != nullptr) {
        if (robot->IsDestroyed()) {
          entities.erase(entities.begin() + i);
          delete entity;
          i--;
          continue;
        }
      }
    }
    entity->Update(dt);
  }
}

/**
 * Get a motionjson's speed, or print a warning if not found
 */
double extractSpeed(const json& motionjson) {
  if (motionjson.contains("speed")) {
    return motionjson["speed"];
  } else if (motionjson.contains("maxSpeed")) {
    return motionjson["maxSpeed"];
  }
  std::cout << "Speed is a required parameter missing from motionjson"
            << std::endl;
  return 0.0;
}

IMotion* SimulationModel::CreateMotion(Vector3 pos, Vector3 dir, double radius,
                                       const json& motionjson) const {
  std::string type =
      motionjson.contains("type") ? motionjson["type"] : "default";

  if (type == "around") {
    if (motionjson.contains("center") && motionjson.contains("radius")) {
      json centerJson = motionjson["center"];
      Vector3 center = Vector3(centerJson[0], centerJson[1], centerJson[2]);
      Vector3 diff = pos - center;
      double angle = diff.GetDirectionRadians();
      return new AroundMotion(center, motionjson["radius"], angle,
                              extractSpeed(motionjson));
    }
  } else if (type == "back_and_forth") {
    if (motionjson.contains("points")) {
      json points = motionjson["points"];
      Vector3 p1 = Vector3(points[0][0], points[0][1], points[0][2]);
      Vector3 p2 = Vector3(points[1][0], points[1][1], points[1][2]);

      return new BackAndForthMotion(p1, p2, extractSpeed(motionjson));
    }
  } else if (type == "braitenberg_behavior") {
    if (motionjson.contains("behavior")) {
      return new BraitenbergMotion(
          radius, width, height, motionjson["behavior"],
          motionjson.contains("target") ? motionjson["target"] : "light",
          motionjson.contains("maxSpeed") ? motionjson["maxSpeed"].get<double>()
                                          : extractSpeed(motionjson),
          extractSpeed(motionjson), this);
    }
  } else if (type == "bounce" || type == "simple") {
    return new BounceMotion(radius, width, height, extractSpeed(motionjson));
  } else if (type == "composite" || type == "inverse-weighted" ||
             type == "percent" || type == "charge-level") {
    std::vector<IMotion*> motions;
    if (motionjson.contains("children")) {
      for (const json& child : motionjson["children"]) {
        motions.push_back(CreateMotion(pos, dir, radius, child));
      }
    }

    if (type == "composite") {
      return new CompositeMotion(motions);
    } else if (type == "inverse-weighted") {
      std::vector<std::string> entityTypes;
      if (motionjson.contains("entity-type")) {
        for (const json& entityType : motionjson["entity-type"]) {
          entityTypes.push_back(entityType);
        }
      }
      return new InverseWeightedMotion(
          motions, entityTypes, motionjson.value("search-radius", 0.0), this);
    } else if (type == "percent") {
      std::vector<double> percentages;
      if (motionjson.contains("percentages")) {
        for (const json& percentage : motionjson["percentages"]) {
          percentages.push_back(percentage);
        }
      }
      return new PercentMotion(motions, percentages);
    } else if (type == "charge-level") {
      std::vector<double> thresholds;
      if (motionjson.contains("thresholds")) {
        for (const json& threshold : motionjson["thresholds"]) {
          thresholds.push_back(threshold);
        }
      }
      return new ChargeLevelMotion(motions, thresholds, this);
    }
  } else if (type == "default") {
    return new DefaultMotion();
  } else if (type == "differential_drive") {
    return new DifferentialDriveMotion(radius, extractSpeed(motionjson));
  } else if (type == "keyboard") {
    return new KeyboardMotion(width, height, radius, extractSpeed(motionjson),
                              motionjson["keys"][0], motionjson["keys"][1],
                              motionjson["keys"][2], motionjson["keys"][3],
                              &this->input_map);
  } else if (type == "love" || type == "aggression" || type == "agression" ||
             type == "fear" || type == "explore") {
    return new BraitenbergMotion(
        radius, width, height, type,
        motionjson.contains("target") ? motionjson["target"] : "light",
        motionjson.contains("maxSpeed") ? motionjson["maxSpeed"].get<double>()
                                        : extractSpeed(motionjson),
        extractSpeed(motionjson), this);
  }

  return new DefaultMotion();
}

IEntity* SimulationModel::CreateEntity(const json& data) const {
  if (!data.contains("position") || !data.contains("direction") ||
      !data.contains("radius") || !data.contains("type")) {
    return nullptr;
  }

  std::string type = data["type"];
  double radius = data["radius"];
  json posjson = data["position"];
  json dirjson = data["direction"];
  Vector3 pos = Vector3(posjson[0], posjson[1], posjson[2]);
  Vector3 dir = Vector3(dirjson[0], dirjson[1], dirjson[2]).Normalized();

  IMotion* motion = nullptr;
  if (!data.contains("motion")) {
    motion = new DefaultMotion();
  } else {
    motion = CreateMotion(pos, dir, radius, data["motion"]);
  }

  if (type == "robot") {
    return new Robot(pos, dir, radius, motion, data.value("capacity", 100.0),
                     this);
  } else if (type == "bv") {
    return new BraitenbergVehicle(pos, dir, radius, motion, this,
                                  data.value("capacity", 100.0));
  } else if (type == "light") {
    return new Light(pos, dir, radius, motion);
  } else if (type == "energy") {
    return new Energy(pos, dir, radius, motion);
  } else if (type == "predator") {
    Predator* pred = new Predator(pos, dir, radius, motion,
                                  data.value("capacity", 100.00), this);

    if (data.contains("disguise")) {
      std::string disguiseType = data["disguise"]["type"];
      std::transform(disguiseType.begin(), disguiseType.end(),
                     disguiseType.begin(), ::tolower);
      if (disguiseType == "light") {
        pred->Disguise<Light>();
        std::cout << "Disguised as Light" << std::endl;
      } else if (disguiseType == "bv") {
        pred->Disguise<BraitenbergVehicle>();
        std::cout << "Disguised as BV" << std::endl;
      } else if (disguiseType == "robot") {
        pred->Disguise<Robot>();
        std::cout << "Disguised as Robot" << std::endl;
      } else if (disguiseType == "energy") {
        pred->Disguise<Energy>();
        std::cout << "Disguised as Energy" << std::endl;
      }
    }
    return pred;

  } else if (type == "water") {
    return new Water(pos, dir, radius, motion);
  }

  delete motion;
  return nullptr;
}

void SimulationModel::AddEntity(IEntity* entity) { entities.push_back(entity); }

void SimulationModel::HandleEvent(const std::string& event, const json& data) {
  if (event == "KeyUp") {
    input_map[data["key"]] = false;
  } else if (event == "KeyDown") {
    input_map[data["key"]] = true;
  }
}

void SimulationModel::RemoveEntity(IEntity* entity) {
  // Only remove if possible
  std::vector<IEntity*>::iterator location =
      std::find(entities.begin(), entities.end(), entity);
  if (location != entities.end()) {
    entities.erase(std::find(entities.begin(), entities.end(), entity));
  }
}
