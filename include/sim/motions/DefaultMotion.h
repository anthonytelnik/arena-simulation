#ifndef DEFAULT_MOTION_H_
#define DEFAULT_MOTION_H_

/**
 * @file DefaultMotion.h
 */

#include "sim/Vector3.h"
#include "sim/motions/IMotion.h"

/**
 * @brief Default motion strategy(do nothing).
 */
class DefaultMotion : public IMotion {
 public:
  /**
   * @brief Constructs a motion that does nothing
   */
  DefaultMotion() { this->speed = 0.0; }

  /**
   * @brief Updates an entity's motion based on this strategy.
   *
   * @param dt The time since the last update
   * @param vel The entity's current velocity
   * @param pos The entity's current position
   * @param outVel The entity's velocity after this update
   * @param outPos The entity's position after this update
   */
  void Update(double dt, Vector3 vel, Vector3 pos, Vector3& outVel,
              Vector3& outPos) override {
    outVel = vel;
    outPos = pos;
  }
};

#endif
