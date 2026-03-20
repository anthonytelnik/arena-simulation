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
   * @param pos The initial position of the robot.
   * @param dir The initial direction of the robot.
   * @param radius The radius of the robot entity.
   * @param arenaWidth The width of the arena.
   * @param arenaHeight The height of the arena.
   * @param motion A json object defining the motion behavior of the robot.
   */
  Robot(Vector3 pos, Vector3 dir, double radius, double arenaWidth,
        double arenaHeight, const json& motion);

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