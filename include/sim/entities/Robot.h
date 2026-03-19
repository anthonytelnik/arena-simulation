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
   * 
   * @param pos initial position of robot.
   * @param dir initial direction of robot.
   * @param radius radius of robot.
   * @param arenaWidth width of arena.
   * @param arenaHeight height of arena.
   * @param motion json describing the motion.
   */
  Robot(Vector3 pos, Vector3 dir, double radius,
        double arenaWidth, double arenaHeight, const json& motion);

  /**
   * @brief Update a robot over time.
   * @param dt A time delta since the last call to Update.
   */
  void Update(double dt);

 private:
  Vector3 vel;
  double arenaWidth;
  double arenaHeight;
  bool collisionMode;
  double collisionTime;
  std::string motion;
};

#endif