#include "sim/motions/ChargeLevelMotion.h"

#include <cmath>

#include "sim/entities/Robot.h"

ChargeLevelMotion::ChargeLevelMotion(const std::vector<IMotion*>& motions,
                                     const std::vector<double>& thresholds,
                                     const ISimulationModel* sim)
    : WeightedMotion(motions), thresholds(thresholds), sim(sim) {}

double ChargeLevelMotion::GetChargeRatio(Vector3 pos) const {
  if (sim == nullptr) {
    return 1.0;
  }

  for (IEntity* entity : sim->GetEntities()) {
    Robot* robot = entity->AsType<Robot>();
    if (robot == nullptr) {
      continue;
    }

    Vector3 robotPos(robot->GetPosition()[0], robot->GetPosition()[1],
                     robot->GetPosition()[2]);
    if ((robotPos - pos).Length() > 1e-6) {
      continue;
    }

    double capacity = robot->GetCapacity();
    if (capacity <= 0.0) {
      return 0.0;
    }
    return robot->GetCharge() / capacity;
  }

  return 1.0;
}

std::vector<double> ChargeLevelMotion::GetWeights(Vector3 pos) const {
  std::vector<double> weights(motions.size(), 0.0);
  if (motions.empty()) {
    return weights;
  }

  double chargeRatio = GetChargeRatio(pos);
  std::size_t index = motions.size() - 1;

  if (!thresholds.empty()) {
    for (std::size_t i = 0; i < thresholds.size() && i < motions.size(); ++i) {
      if (chargeRatio <= thresholds[i]) {
        index = i;
        break;
      }
    }
  } else {
    double scaled = chargeRatio * motions.size();
    std::size_t bucket = static_cast<std::size_t>(std::floor(scaled));
    if (bucket >= motions.size()) {
      bucket = motions.size() - 1;
    }
    index = bucket;
  }

  weights[index] = 1.0;
  return weights;
}
