#include "sim/entities/Predator.h"

void Predator::Update(double dt) {
  if (sim != nullptr) {

    // Check all entities in the simulation.
    // Check if Predator can Recharge from an Energy entity.
    for (IEntity* entity : sim->GetEntities()) {
      Energy* energy = entity->AsType<Energy>();
      if (energy != nullptr) {
        charge += energy->GetRechargeAtPosition(pos, dt);
        continue;
      }

      // Predators can interact with other Robots
      Robot* robot = dynamic_cast<Robot*>(entity);
      if (robot != nullptr && robot == this) {
        continue;
      }
      if (robot != nullptr && robot->GetCharge() > 0.001) {
        double dist = (robot->GetPositionVec() - pos).Length();
        if (dist >= 100) {
          continue;
        }
        // If a Robot gets close to an aggressive Predator, it reveals itself.
        if (isAggressive_ && GetTypeName() != "predator") {
          RevealPredator();
          std::cout << "Predator revealed!" << std::endl;
        }
        // If they intersect, steal the other robot's energy
        // If the Predator is aggressive, destroy the other Robot.
        if (dist < radius + robot->GetRadius()) {
          StealEnergy(robot);
          if (isAggressive_) {
            robot->SetDestroyed(true);
          }
        }
      }
    }
  }

  if (charge > capacity) {
    charge = capacity;
  }

  if (charge > 0.0) {
  Vector3 oldPos = pos;
  EntityBase::Update(dt);

  double dx = pos[0] - oldPos[0];
  double dy = pos[1] - oldPos[1];
  double horizontalDist = std::sqrt(dx * dx + dy * dy);
  charge -= ((horizontalDist * 50.0) + 0.01) * (dt / 50.0) * (radius / 50.0);
  if (charge < 0.0) {
    charge = 0.0;
  }
  }
  else {
    charge = 0.0;
  }
}

void Predator::StealEnergy(Robot* prey) {
  double preyCharge = prey->GetCharge();
  if (preyCharge < 0.001) {
    return;
  }
  std::cout << "Energy stolen by Predator " << GetId() << std::endl;
  std::cout << "Old Energy: " << charge << ", ";
  charge = std::min(charge + preyCharge, capacity);
  std::cout << "Current Energy: " << charge << std::endl << std::endl;
  
  prey->SetCharge(0.0);
}

bool Predator::HasAggressionMotion(IMotion* motion) const {
  const std::type_info& motionType = typeid(*motion);

  // If the motion is a BraitenbergMotion, simply check if it has 
  // the aggression behavior.
  if (motionType == typeid(BraitenbergMotion)) {
    BraitenbergMotion* bm = static_cast<BraitenbergMotion*>(motion);
    return bm->GetBehavior() == "aggression" ||
           bm->GetBehavior() == "agression";
  }
  // If it's one of the CompositeMotions, get the motions vector and search for
  // a BraitenbergMotion with the aggression behavior.
  if (motionType == typeid(CompositeMotion) ||
      motionType == typeid(InverseWeightedMotion)) {
    CompositeMotion* cm = static_cast<CompositeMotion*>(motion);
    for (IMotion* m : cm->GetMotions()) {
      BraitenbergMotion* bm = dynamic_cast<BraitenbergMotion*>(m);
      if (bm && (bm->GetBehavior() == "aggression" ||
                 bm->GetBehavior() == "agression"))
        return true;
    }
  }
  return false;
}
