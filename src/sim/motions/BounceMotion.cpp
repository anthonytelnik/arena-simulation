
#include "sim/motions/BounceMotion.h"

void BounceMotion::Update(double dt, Vector3 vel, Vector3 pos, Vector3& outPos, Vector3& outVel) {
  outVel = vel;

  // /** @if The entity collides with the right wall. */
  // if (pos[0] >= arenaWidth - radius) {
  //   outVel = outVel - (borderRight * Vector3::Dot(borderRight, outVel)) * 2;
  // }

  // /** @else The entity collides with the left wall. */
  // else if (pos[0] <= radius) {
  //   outVel = outVel - (borderLeft * Vector3::Dot(borderLeft, outVel)) * 2;
  // }

  // /** @if The entity collides with the top wall. */
  // if (pos[1] >= arenaHeight - radius) {
  //   outVel = outVel - (borderTop * Vector3::Dot(borderTop, outVel)) * 2;
  // }

  // /** @else The entity collides with the bottom wall. */
  // else if (pos[1] <= radius) {
  //   outVel = outVel - (borderBottom * Vector3::Dot(borderBottom, outVel)) * 2;
  // }

  outPos = pos + outVel * dt;
  // outPos = pos + Vector3(0, 0, 0) * dt;
  // dir = outVel.Normalized();
}
