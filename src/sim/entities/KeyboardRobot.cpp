/**
 * @file Robot.cpp
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#define _USE_MATH_DEFINES
#include "sim/entities/Keyboard.h"

#include <cmath>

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
  this->motion = motion["type"]; // not really needed

  // init keyboard
  this->keyboard.forwards = motion["keys"][0];
  this->keyboard.right = motion["keys"][1];
  this->keyboard.backwards = motion["keys"][2];
  this->keyboard.left = motion["keys"][3];


  this->input = input_map;

  // Initialize entity variables
  this->pos = pos;
  this->radius = radius;
  vel = dir * speed;
  this->dir = dir;

  // Arena information is need for wall collisions.
  this->arenaWidth = arenaWidth;
  this->arenaHeight = arenaHeight;
}

void KeyboardRobot::Update(double dt) {
  // lambda since we need to chck this a few times
  auto isPressed = [this](const std::string& key) {
      if (!this->input) {
      return false;
      }
      auto keyState = this->input->find(key);
      if (keyState == this->input->end()) {
      return false;
      }
      return keyState->second;
  };
  
  bool forwardsPressed = isPressed(this->keyboard.forwards);
  bool rightPressed = isPressed(this->keyboard.right);
  bool leftPressed = isPressed(this->keyboard.left);
  bool backwardsPressed = isPressed(this->keyboard.backwards);
  
  // to cancel out when a user is say pressing a and s at the same time
  int linInput = static_cast<int>(forwardsPressed) - static_cast<int>(backwardsPressed);
  int angInput = static_cast<int>(leftPressed) - static_cast<int>(rightPressed);
  
  if (angInput != 0) {
      double turnRate = M_PI;
      double angle = angInput * turnRate * dt;
      double dx = dir[0] * std::cos(angle) - dir[1] * std::sin(angle);
      double dy = dir[0] * std::sin(angle) + dir[1] * std::cos(angle);
      dir[0] = dx;
      dir[1] = dy;
      dir = dir.Normalized();
  }

  vel = dir * (speed * linInput);

  // Euler Integration: Integrate position based on the velocity.
  pos = pos + vel * dt;
  
  // check the bounds
  if (pos[0] > arenaWidth - radius) {
      pos[0] = arenaWidth - radius;
  }
  if (pos[0] < radius) {
      pos[0] = radius;
  }
  if (pos[1] > arenaHeight - radius) {
      pos[1] = arenaHeight - radius;
  }
  if (pos[1] < radius) {
      pos[1] = radius;
  }
}
