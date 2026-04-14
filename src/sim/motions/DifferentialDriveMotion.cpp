#include "sim/motions/DifferentialDriveMotion.h"

void DifferentialDriveMotion::SetWheelVelocities(double left, double right) {
  leftVelocity = left;
  rightVelocity = right;
}

void DifferentialDriveMotion::SetDirection(Vector3 dir) {
  ddk.SetDirection(dir);
}

void DifferentialDriveMotion::Update(double dt, Vector3 vel, Vector3 pos,
                                     Vector3& outVel, Vector3& outPos) {
  // It might be the case that the root entity is a composite motion with many
  // braitenberg submotions. We need to reset the ddk's information before
  // calling update at all.
  ddk.SetPosition(pos);
  ddk.SetDirection(vel.Length() > 0.0 ? vel.Normalized() : Vector3(1, 0, 0));
  ddk.Update(dt, leftVelocity, rightVelocity, outPos, outVel);
}
