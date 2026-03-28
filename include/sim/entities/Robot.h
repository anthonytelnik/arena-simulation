/**
 * @file Robot.h
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#ifndef ROBOT_H_
#define ROBOT_H_

#include "EntityBase.h"

/**
 * @brief Defines a robot that can move around in an arena.
 */
class Robot : public EntityBase {
 public:
  /**
   * @brief Initialize a robot with a motion behavior.
   */
  Robot(Vector3 pos, Vector3 dir, double radius, IMotion *motion)
    : EntityBase(pos, dir, radius, motion) {
    // Set the type and the type name of the entity. (Do this with all entities)
    SetType<Robot>("Robot");
  }

};

#endif