/**
 * @file Robot.cpp
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#define _USE_MATH_DEFINES
#include "sim/entities/Keyboard.h"

#include "sim/motions/KeyboardMotion.h"

KeyboardRobot::KeyboardRobot(Vector3 pos, Vector3 dir, double radius,
  double arenaWidth, double arenaHeight, const json& motion,
  const std::unordered_map<std::string, bool>* input_map
) {

  // Set the type and the type name of the entity. (Do this with all entities)
  SetType<KeyboardRobot>("KeyboardRobot");

  // Initialize motion variables
  if (motion.contains("speed")) {
    this->speed = motion["speed"];
  }

  // Initialize entity variables
  this->pos = pos;
  this->radius = radius;
  vel = dir * speed;
  this->dir = dir;
  SetMotion(new KeyboardMotion(
    arenaWidth,
    arenaHeight,
    radius,
    dir,
    speed,
    motion["keys"][0],
    motion["keys"][1],
    motion["keys"][2],
    motion["keys"][3],
    input_map
  ));
}

void KeyboardRobot::Update(double dt) {
  if (motion == nullptr) {
      return;
  }

  Vector3 outVel;
  Vector3 outPos;
  motion->Update(dt, vel, pos, outVel, outPos);
  vel = outVel;
  pos = outPos;
  if (vel.Length() > 0.0) {
      dir = vel.Normalized();
  }
}
