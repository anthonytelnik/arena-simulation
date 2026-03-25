#include "sim/motions/BackAndForthMotion.h"

void BackAndForthMotion::Update(double dt, Vector3 vel, Vector3 pos, Vector3 &outVel, Vector3 &outPos) {
    outVel = vel;
    outPos = pos;

    if (toP2 == true) {
        Vector3 dir = (p2 - pos).Normalized();
        outVel = dir * speed;
        outPos = pos + (outVel * dt);
        if ((p2 - outPos).Length() < 1.0) {
            toP2 = false;
        }
    } else {
        Vector3 dir = (p1 - pos).Normalized();
        outVel = dir * speed;
        outPos = pos + (outVel * dt);
        if ((p1 - outPos).Length() < 1.0) {
            toP2 = true;
        }
    }
}

