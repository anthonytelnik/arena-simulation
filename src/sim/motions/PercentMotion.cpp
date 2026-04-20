#include "sim/motions/PercentMotion.h"

#include <numeric>

PercentMotion::PercentMotion(const std::vector<IMotion*>& motions,
                             const std::vector<double>& percentages)
    : WeightedMotion(motions), percentages(percentages) {}

std::vector<double> PercentMotion::GetWeights(Vector3 pos) const {
  (void)pos;

  std::vector<double> weights = percentages;
  if (weights.size() < motions.size()) {
    weights.resize(motions.size(), 0.0);
  }

  double sum = std::accumulate(weights.begin(), weights.end(), 0.0);
  if (sum <= 0.0 && !motions.empty()) {
    return std::vector<double>(motions.size(), 1.0 / motions.size());
  }

  for (double& weight : weights) {
    weight /= sum;
  }

  return weights;
}
