#include "sim/entities/Robot.h"

#include <cmath>

#include "sim/SimulationModel.h"
#include "sim/entities/Energy.h"
#include "sim/entities/Predator.h"

Robot::Robot(Vector3 pos, Vector3 dir, double radius, IMotion *motion,
             double capacity, const SimulationModel *sim)
    : EntityBase(pos, dir, radius, motion), charge(capacity), capacity(capacity), sim(sim) {
  SetType<Robot>("Robot");
}

void Robot::Update(double dt) {
  Vector3 oldPos = pos;

  if (charge > 0.0) {
    EntityBase::Update(dt);

    double dx = pos[0] - oldPos[0];
    double dy = pos[1] - oldPos[1];
    double horizontalDist = std::sqrt(dx * dx + dy * dy);

    charge -= 50.0 * ((horizontalDist + 0.01) * (dt / 50.0) * (radius / 50.0));
  } else {
    vel = Vector3(0, 0, 0);
  }

  if (sim != nullptr) {
    for (IEntity* entity : sim->GetEntities()) {
      Energy* energy = entity->AsType<Energy>();
      
      // Only add energy if it's not a Predator disguised as an Energy.
      if (energy != nullptr && typeid(*entity) != typeid(Predator)) {
        charge += energy->GetRechargeAtPosition(pos, dt);
      }
    }
  }

  if (charge > capacity) {
    charge = capacity;
  } else if (charge < 0.0) {
    charge = 0.0;
  }
}
