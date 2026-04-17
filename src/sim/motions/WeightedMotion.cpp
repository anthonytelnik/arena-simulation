#include "sim/motions/WeightedMotion.h"

void WeightedMotion::Update(double dt, Vector3 vel, Vector3 pos,
                            Vector3& outVel, Vector3& outPos) {
  outVel = vel;
  outPos = pos;

  std::vector<double> weights = GetWeights(pos);
  if (weights.size() < motions.size()) {
    weights.resize(motions.size(), 0.0);
  }

  for (std::size_t i = 0; i < motions.size(); ++i) {
    Vector3 nextVel = outVel;
    Vector3 nextPos = outPos;
    motions[i]->Update(dt * weights[i], outVel, outPos, nextVel, nextPos);
    outVel = nextVel;
    outPos = nextPos;
  }
}
