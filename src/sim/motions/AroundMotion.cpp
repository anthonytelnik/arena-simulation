#include "sim/motions/AroundMotion.h"

void AroundMotion::Update(double dt, Vector3 pos, Vector3 dir, Vector3& outPos, Vector3& outDir) {
  if (centerRadius <= 0.0) {
    return;
  }
  double omega = velocity / centerRadius;
  angle -= omega * dt;
  outPos = Vector3(
      center[0] + centerRadius * std::cos(angle),
      center[1] + centerRadius * std::sin(angle),
      0
  );
  outDir = Vector3(-std::sin(angle), std::cos(angle), 0).Normalized();
}