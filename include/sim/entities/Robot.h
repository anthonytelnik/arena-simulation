/**
 * @file Robot.h
 * @brief Declaration of the Robot entity class.
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#ifndef ROBOT_H_
#define ROBOT_H_

#include "EntityBase.h"

/**
 * @brief Defines a robot that can move around in an arena.
 * 
 * The Robot class represents an entity that navigates the arena
 * using specific motion behavior. It can respond to collisions and
 * stay within the arena.
 */
class Robot : public EntityBase {
 public:
  /**
   * @brief Constructs a Robot with position, direction, and motion behavior.
   * 
   * @param pos Initial position of the robot.
   * @param dir Initial direction of the robot.
   * @param radius Radius of the robot.
   * @param arenaWidth Width of the simulation arena.
   * @param arenaHeight Height of the simulation arena.
   * @param motion JSON object with robot's motion behavior type.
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