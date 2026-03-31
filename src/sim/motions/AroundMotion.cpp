#include "sim/motions/AroundMotion.h"

#include <cmath>

void AroundMotion::Update(double dt, Vector3 vel, Vector3 pos, Vector3 &outVel, Vector3 &outPos) {
    outVel = vel;
    outPos = pos;

    if (radius <= 0.0) {
        return;
    }

    double omega = speed / radius;
    // I think the submission now requires the other way around
    angle += omega * dt;

    outPos[0] = center[0] + radius * cos(angle);
    outPos[1] = center[1] + radius * sin(angle);
    outPos[2] = 0;

    outVel = Vector3(-sin(angle), cos(angle), 0).Normalized() * speed;
}
