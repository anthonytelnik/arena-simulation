/**
 * @file Robot.cpp
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#define _USE_MATH_DEFINES
#include "sim/entities/Keyboard.h"

#include "sim/motions/KeyboardMotion.h"

KeyboardRobot::KeyboardRobot(Vector3 pos, Vector3 dir, double radius, double speed,
  IMotion *motion
) {

  // Set the type and the type name of the entity. (Do this with all entities)
  SetType<KeyboardRobot>("KeyboardRobot");

  // Initialize entity variables
  this->pos = pos;
  this->radius = radius;
  vel = dir * speed;
  this->dir = dir;
  SetMotion(motion);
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
