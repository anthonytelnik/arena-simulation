#include "sim/motions/CompositeMotion.h"

#include <iostream>

#include "sim/motions/IMotion.h"

void CompositeMotion::Update(double dt, Vector3 vel, Vector3 pos,
                             Vector3& outVel, Vector3& outPos) {
  Vector3 tempOutVel = vel;
  Vector3 tempOutPos = pos;

  for (int i = 0; i < motions.size(); i++) {
    motions[i]->Update(dt / motions.size(), vel, pos, tempOutVel, tempOutPos);
    vel = tempOutVel;
    pos = tempOutPos;
  }

  outVel = tempOutVel;
  outPos = tempOutPos;
}