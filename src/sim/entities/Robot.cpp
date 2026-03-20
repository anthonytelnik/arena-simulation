/**
 * @file Robot.cpp
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#define _USE_MATH_DEFINES
#include "sim/entities/Robot.h"

#include <cmath>

Robot::Robot(Vector3 pos, Vector3 dir, double radius, double arenaWidth,
             double arenaHeight, const json& motion) {
  // Set the type and the type name of the entity. (Do this with all entities)
  SetType<Robot>("Robot");

  // Initialize motion variables
  if (motion.contains("speed")) {
    this->speed = motion["speed"];
  }
  this->motion = motion["type"];

  // Initialize entity variables
  this->pos = pos;
  this->radius = radius;
  vel = dir * speed;
  this->dir = dir;

  // Arena information is need for wall collisions.
  this->arenaWidth = arenaWidth;
  this->arenaHeight = arenaHeight;

  // Entity is originally, not colliding with a wall
  collisionMode = false;
  collisionTime = 0.0;
}

void Robot::Update(double dt) {
  // Simple motion
  if (motion == "simple") {
    collisionTime += dt;

    // Euler Integration: Integrate position based on the velocity.
    pos = pos + vel * dt;

    // Check to see if the robot collides with the wall
    if (pos[0] > arenaWidth - radius || pos[1] > arenaHeight - radius ||
        pos[0] < radius || pos[1] < radius) {
      // Register a collision and the time since a collision
      collisionMode = true;
      collisionTime = 0.0;

      // Reverse direction and go backwards one time step (euler integration).
      vel = vel * -1.0;
      pos = pos + vel * dt;
    }

    // If it has been two seconds after a collision, rotate 45 degrees.
    if (collisionMode && collisionTime > 2.0) {
      collisionMode = false;
      double angle = M_PI / 4.0;
      double vx = vel[0] * std::cos(angle) - vel[1] * std::sin(angle);
      double vy = vel[0] * std::sin(angle) + vel[1] * std::cos(angle);
      vel[0] = vx;
      vel[1] = vy;
      vel = vel.Normalized() * speed;
    }

    // Calculate normalized direction and speed based on the velocity
    dir = vel.Normalized();
    speed = vel.Length();
  }
}
