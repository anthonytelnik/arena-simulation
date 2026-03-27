#include "sim/motions/CompositeMotion.h"
#include "sim/motions/IMotion.h"

#include <iostream>

void CompositeMotion::Update(double dt, Vector3 vel, Vector3 pos, Vector3 &outVel, Vector3 &outPos) {
    motions[currentIndex]->Update(dt, vel, pos, outVel, outPos);
    currentIndex = (currentIndex + 1) % motions.size();
}