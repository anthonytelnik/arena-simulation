/**
 * @file Water.h
 */

#ifndef WATER_H_
#define WATER_H_

#include "EntityBase.h"

/**
 * @brief Defines a water entity in the arena.
 */
class Water : public EntityBase {
 public:
  /**
   * @brief Initialize the water.
   */
  Water(Vector3 pos, Vector3 dir, double radius, IMotion* motion);

  /**
   * @brief Get the amount of charge to drain at a given position and time .
   * @param robotPos The position of the robot.
   * @param capacity The robot's capacity.
   * @param dt The time delta.
   * @return The amount of charge the robot should lose.
   */
  double GetDrainAtPosition(const Vector3& robotPos, double capacity,
                            double dt) const;
};

#endif
