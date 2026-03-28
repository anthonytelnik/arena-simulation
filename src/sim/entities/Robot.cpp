/**
 * @file Robot.cpp
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#define _USE_MATH_DEFINES
#include "sim/entities/Robot.h"
#include "sim/motions/BounceMotion.h"

#include <cmath>
#include <iostream>

Robot::Robot(Vector3 pos, Vector3 dir, double radius,
  double arenaWidth, double arenaHeight, const json& motionjson) {

  // Set the type and the type name of the entity. (Do this with all entities)
  SetType<Robot>("Robot");

  // Initialize motion variables
  if (motionjson.contains("speed")) {
    this->speed = motionjson["speed"];
  }
  this->motionType = motionjson["type"];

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

  // Robot starts will full energy
  charge = 100.0;

  if (motionType == "bounce") {
    SetMotion(new BounceMotion(radius, arenaWidth, arenaHeight, dir, speed));
  }
}

void Robot::Update(double dt) {
  Vector3 oldPos = pos;
  if (motion) {
      Vector3 outVel, outPos;
      motion->Update(dt, vel, pos, outVel, outPos); 
      vel = outVel;
      pos = outPos;
      if (vel.Length() > 0.0) {
          dir = vel.Normalized();
      }
    }
  // Horizontal distance
  double dx = pos[0] - oldPos[0];
  double dy = pos[1] - oldPos[1];
  double horizontalDist = std::sqrt(dx * dx + dy * dy);

  // Update energy (50.0 was added as a constant value as the energy drains too slow with this formula)
  charge -= 50.0 * ((horizontalDist + 0.01) * (dt / 50.0) * (radius / 50.0));
  std::cout << "Robot " << name << " charge: " << charge << std::endl;
}
