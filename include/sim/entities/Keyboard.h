/**
 * @file Robot.h
 * 
 * @author Adit Kadepurkar
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#ifndef KEYBOARD_H_
#define KEYBOARD_H_

#include "EntityBase.h"

struct KeyBoard {
  std::string forwards;
  std::string left;
  std::string right;
  std::string backwards;
};

/**
 * @brief Defines a robot that can move around in an arena.
 */
class KeyboardRobot : public EntityBase {
 public:
  /**
   * @brief Initialize a keyboard controllled robot.
   */
  KeyboardRobot(Vector3 pos, Vector3 dir, double radius,
        double arenaWidth, double arenaHeight, const json& motion,
        const std::unordered_map<std::string, bool>* input_map
      );

  /**
   * @brief Update a robot over time.
   * @param dt A time delta since the last call to Update.
   */
  void Update(double dt);

 private:
  Vector3 vel;
  double arenaWidth;
  double arenaHeight;
  std::string motion;
  const std::unordered_map<std::string, bool>* input;
  KeyBoard keyboard;
};

#endif