#include "sim/entities/Predator.h"

void Predator::Attack() {
  if (!HasAggressionMotion(motion)) return;

  for (IEntity* entity : sim->GetEntities()) {
    if (!entity->IsType<Robot>()) continue;
    Robot* prey = entity->AsType<Robot>();

    double dist = (prey->GetPositionVec() - pos).Length();
    if (dist >= 100) continue;

    RevealPredator();

    if (dist < radius + prey->GetRadius()) {
      StealEnergy(prey);
      sim->RemoveEntity(prey);
    }
  }
}

void Predator::StealEnergy(Robot* prey) {
  charge = std::min(charge + prey->GetCharge(), capacity);
  prey->SetCharge(0.0);
}

static bool HasAggressionMotion(IMotion* motion) {
  if (typeid(*motion) == typeid(BraitenbergMotion)) {
    BraitenbergMotion* bm = static_cast<BraitenbergMotion*>(motion);
    return bm->GetBehavior() == "aggression" ||
           bm->GetBehavior() == "agression";
  }
  if (typeid(*motion) == typeid(CompositeMotion)) {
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
