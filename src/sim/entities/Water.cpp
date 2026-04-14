/**
 * @file Water.cpp
 */

#include "sim/entities/Water.h"

Water::Water(Vector3 pos, Vector3 dir, double radius, IMotion* motion)
    : EntityBase(pos, dir, radius, motion) {
  SetType<Water>("water");
}

double Water::GetDrainAtPosition(const Vector3& robotPos, double currentCharge,
                                 double dt) const {
  double dist = (robotPos - pos).Length();
  if (dist <= radius) {
    return currentCharge * 0.1 * dt;
  }
  return 0.0;
}
