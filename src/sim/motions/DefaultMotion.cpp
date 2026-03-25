#include "sim/motions/DefaultMotion.h"

void DefaultMotion::Update(double dt, Vector3 vel, Vector3 pos, Vector3 &outVel, Vector3 &outPos) {
  outVel = vel;
  outPos = pos;
}
