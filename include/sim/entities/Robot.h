/**
 * @file Robot.h
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#ifndef ROBOT_H_
#define ROBOT_H_

#include "sim/entities/EntityBase.h"
#include "core/ISimulationModel.h"

class SimulationModel;
class Predator;

/**
 * @brief Defines a robot that can move around in an arena.
 */
class Robot : public EntityBase {
 public:
  /**
   * @brief Initialize a robot with a motion behavior.
   * @param pos Initial position of the robot.
   * @param dir Initial direction of the robot.
   * @param radius Radius of the robot.
   * @param motion Motion behavior of the robot.
   * @param capacity Maximum charge capacity of the robot.
   * @param sim Reference to the simulation model for accessing other entities.
   */
  Robot(Vector3 pos, Vector3 dir, double radius, IMotion* motion,
        double capacity = 100.0, const ISimulationModel* sim = nullptr);

  /**
   * @brief Update a robot over time.
   * @param dt A time delta since the last call to Update.
   */
  void Update(double dt) override;

  /**
   * @brief Get the robot's current charge level.
   * @return The robot's current charge level.
   */
  double GetCharge() const { return charge; }

  /**
   * @brief Get the robot's maximum charge capacity.
   * @return The robot's maximum charge capacity.
   */
  double GetCapacity() const { return capacity; }

  /**
   * @brief Set the robot's current charge level.
   * @param value The new charge level.
   */
  void SetCharge(double value) { charge = value; }
  
  /**
   * @brief Drain the robot's charge by a certain amount.
   * @param dt A time delta since the last call to Update.
   * @param oldPos The robot's position before the current update.
   */
  void MovementDrain(double dt, const Vector3& oldPos);

  /**
   * @brief Recharge the robot's charge by a certain amount.
   * @param dt A time delta since the last call to Update.
   * @param oldPos The robot's position before the current update.1
   */
  void EnergyInteractions(double dt);

  /**
   * @brief Returns if a Robot entity has been destroyed by a Predator entity.
   */
  bool IsDestroyed() { return destroyed_; }

  /**
   * @brief Sets a Robot entity's status as "destroyed" by a Predator entity.
   * This function is used during a Predator's Update method.
   */
  void SetDestroyed(bool val) { destroyed_ = val; }

 protected:
  double charge;
  double capacity;
  const ISimulationModel* sim;
  bool destroyed_ = false;
};

#endif
