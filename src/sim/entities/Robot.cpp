#include "sim/entities/Robot.h"

Robot::Robot(Vector3 pos, Vector3 dir, double radius, IMotion *motion)
    : EntityBase(pos, dir, radius, motion) {
    // Set the type and the type name of the entity. (Do this with all entities)
    SetType<Robot>("Robot");
  }