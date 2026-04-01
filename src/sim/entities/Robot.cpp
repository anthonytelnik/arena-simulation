#include "sim/entities/Robot.h"

#include <cmath>
#include <iostream>

#include "sim/SimulationModel.h"
#include "sim/entities/Energy.h"
#include "sim/entities/Predator.h"
#include "sim/entities/Water.h"

Robot::Robot(Vector3 pos, Vector3 dir, double radius, IMotion *motion,
             double capacity, const SimulationModel *sim)
    : EntityBase(pos, dir, radius, motion), charge(capacity), capacity(capacity), sim(sim) {
  SetType<Robot>("Robot");
}

void Robot::Update(double dt) {
  Recharge(dt);

  if (charge > 0.0) {
      Vector3 oldPos = pos;
      EntityBase::Update(dt);
      Drain(dt, oldPos);
  } else {
      charge = 0.0;
  }
}

void Robot::Drain(double dt, const Vector3& oldPos) {
  if (sim != nullptr) {
    for (IEntity* entity : sim->GetEntities()) {
      Energy* energy = entity->AsType<Energy>();

      // Only recharge from true energy sources
      if (energy != nullptr && typeid(*entity) != typeid(Predator)) {
          charge += energy->GetRechargeAtPosition(pos, dt);
      }

      Water* water = entity->AsType<Water>();
      if (water != nullptr) {
        charge -= water->GetDrainAtPosition(pos, charge, dt);
      }
    }
  }

  if (charge < 0.0) {
    charge = 0.0;
  }

  if (charge > 0.0) {
    double dx = pos[0] - oldPos[0];
    double dy = pos[1] - oldPos[1];
    double horizontalDist = std::sqrt(dx * dx + dy * dy);

    charge -= ((horizontalDist * 50.0) + 0.01) * (dt / 50.0) * (radius / 50.0);

    if (charge < 0.0) {
        charge = 0.0;
    }
  }
}

void Robot::Recharge(double dt) {
  if (sim == nullptr) return;

  for (IEntity* entity : sim->GetEntities()) {
      Energy* energy = entity->AsType<Energy>();

      // Only recharge from true energy sources
      if (energy != nullptr && typeid(*entity) != typeid(Predator)) {
          charge += energy->GetRechargeAtPosition(pos, dt);
      }
  }
}
