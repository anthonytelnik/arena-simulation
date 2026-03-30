/**
 * @file Energy.cpp
 *
 * @author Anthony Telnik
 */

#include "sim/entities/Energy.h"

Energy::Energy(Vector3 pos, Vector3 dir, double radius, IMotion *motion)
    : Light(pos, dir, radius, motion) {
  SetType<Energy>("energy");
}

double Energy::GetRechargeAtPosition(const Vector3& robotPos, double dt) const {
  double dist = (robotPos - pos).Length();
  if (dist <= radius) {
    return dt * 100.0 / 5.0;
  }
  return 0.0;
}
