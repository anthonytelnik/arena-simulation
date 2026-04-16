#include "sim/entities/Predator.h"

Predator::Predator(Vector3 pos, Vector3 dir, double radius, IMotion* motion, 
                   double capacity, const SimulationModel* sim)
    : Robot(pos, dir, radius, motion, capacity, sim) {  
    isAggressive_ = HasAggressionMotion(motion); 
    SetType<Predator>("predator");
  }

void Predator::Update(double dt) {
    // Use Robot's Recharge method
    EnergyInteractions(dt);

    if (charge > 0.0) {
        Vector3 oldPos = pos;
        EntityBase::Update(dt);

        // Use Robot's Drain method
        MovementDrain(dt, oldPos);
    } else {
        charge = 0.0;
    }

  if (sim != nullptr) {
    // Check all entities in the simulation.
    // Check if Predator can Recharge from an Energy entity.
    for (IEntity* entity : sim->GetEntities()) {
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
          StealEnergy(robot, dt);
          // if (isAggressive_) {
          //   robot->SetDestroyed(true);
          // }
        }
      }
    }
  }
}

void Predator::StealEnergy(Robot* prey, double dt) {
  double preyCharge = prey->GetCharge();
  if (preyCharge < 0.0) {
    return;
  }

  double chargeChange = std::min(dt * 100.0 / 5.0, preyCharge);
  charge += chargeChange;
  prey->SetCharge(preyCharge - chargeChange);
  std::cout << "Energy drained by Predator " << GetId() << ": " << chargeChange << std::endl;
  // std::cout << "Old Energy: " << charge << ", ";
  // charge = std::min(charge + preyCharge, capacity);
  // std::cout << "Current Energy: " << charge << std::endl << std::endl;
  
  // prey->SetCharge(5.0);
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
