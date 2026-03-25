#ifndef BRAITENBERG_BEHAVIOR_H
#define BRAITENBERG_BEHAVIOR_H

#include "IMotion.h"
#include "sim/physics/DifferentialDriveKinematics.h"

/**
 * @brief Defines movement for Braitenberg entities
 * @note Entities with this movement MUST have two light sensors
 */
class BraitenbergBehavior: public IMotion {
  public:
  BraitenbergBehavior() {}
  ~BraitenbergBehavior() = default;

  void Update(double dt, Vector3 vel, Vector3 pos, Vector3& outPos, Vector3& outVel) override;

  private:

};

#endif