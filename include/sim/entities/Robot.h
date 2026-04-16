/**
 * @file Robot.h
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#ifndef ROBOT_H_
#define ROBOT_H_

#include "sim/entities/EntityBase.h"

class SimulationModel;
class Predator;

/**
 * @brief Defines a robot that can move around in an arena.
 */
class Robot : public EntityBase {
 public:
  /**
   * @brief Initialize a robot with a motion behavior.
   */
  Robot(Vector3 pos, Vector3 dir, double radius, IMotion *motion,
        double capacity = 100.0, const SimulationModel *sim = nullptr);

  /**
   * @brief Update a robot over time.
   * @param dt A time delta since the last call to Update.
   */
  void Update(double dt) override;

  double GetCharge() const { return charge; }

  double GetCapacity() const { return capacity; }
  
  void SetCharge(double value) { charge = value; }

  void MovementDrain(double dt, const Vector3& oldPos);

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
  const SimulationModel* sim;
  bool destroyed_ = false;
};

#endif
