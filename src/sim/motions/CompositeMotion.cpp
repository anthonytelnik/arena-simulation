#include "sim/motions/CompositeMotion.h"
#include "sim/motions/IMotion.h"

void CompositeMotion::Update(double dt, Vector3 vel, Vector3 pos, Vector3& outPos, Vector3& outVel) {
  motions[currentIndex]->Update(dt, vel, pos, outVel, outPos);
  currentIndex = (currentIndex + 1) % motions.size();
}