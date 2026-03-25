#include "sim/motions/DifferentialDriveMotion.h"

void DifferentialDriveMotion::SetWheelVelocities(double left, double right) {
    leftVelocity = left;
    rightVelocity = right;
}

void DifferentialDriveMotion::SetDirection(Vector3 dir) {
    ddk.SetDirection(dir);
}

void DifferentialDriveMotion::Update(double dt, Vector3 vel, Vector3 pos, Vector3 &outVel, Vector3 &outPos) {
    ddk.Update(dt, leftVelocity, rightVelocity, outPos, outVel);
}
