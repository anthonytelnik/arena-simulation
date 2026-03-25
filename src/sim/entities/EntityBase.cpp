/**
 * @file EntityBase.cpp
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#include "sim/entities/EntityBase.h"
#include "sim/motions/IMotion.h"

EntityBase::EntityBase() {

  static int count = 0;
  id = count;
  count++;
  SetType<EntityBase>("Entity");
  radius = 10.0;
  speed = 0.0;
  entityMotion = nullptr;
}

/**
 * @note Although EntityBase's pos is changed during the motion's Update(),
 * EntityBase's dir is not, so it must set to the normalized vel Vector3.
 */
void EntityBase::Update(double dt) {
  if (entityMotion) {
    Vector3 vel = dir * speed;
    entityMotion->Update(dt, vel, pos, vel, pos);
    dir = vel.Normalized();
  }
}

