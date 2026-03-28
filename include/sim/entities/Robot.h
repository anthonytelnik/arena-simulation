/**
 * @file Robot.h
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#ifndef ROBOT_H_
#define ROBOT_H_

#include "EntityBase.h"
#include "sim/SimulationModel.h"

/**
 * @brief Defines a robot that can move around in an arena.
 */
class Robot : public EntityBase {
 public:
  /**
   * @brief Initialize a robot with a motion behavior.
   */
  Robot(Vector3 pos, Vector3 dir, double radius,
        double arenaWidth, double arenaHeight, double capacity, const json& motionjson, const SimulationModel *sim);

  /**
   * @brief Update a robot over time.
   * @param dt A time delta since the last call to Update.
   */
  void Update(double dt);

public:
  double charge;
      

protected:
  Vector3 vel;
  double arenaWidth;
  double arenaHeight;
  bool collisionMode;
  double collisionTime;
  std::string motionType;
  double capacity;
  const SimulationModel* sim;
};

#endif