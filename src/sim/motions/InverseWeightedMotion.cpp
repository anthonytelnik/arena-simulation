#include "sim/motions/InverseWeightedMotion.h"

#include <algorithm>
#include <cctype>
#include <limits>

static std::string ToLower(std::string value) {
  for (char& c : value) {
    c = std::tolower(static_cast<unsigned char>(c));
  }
  return value;
}

static std::string GetEntityTypeName(const IEntity* entity) {
  std::string name = entity->GetName();
  std::size_t space = name.find(' ');
  if (space != std::string::npos) {
    name = name.substr(0, space);
  }
  return ToLower(name);
}

InverseWeightedMotion::InverseWeightedMotion(
    const std::vector<IMotion*>& motions,
    const std::vector<std::string>& entityTypes,
    double searchRadius,
    const SimulationModel* sim)
    : WeightedMotion(motions),
      entityTypes(entityTypes),
      searchRadius(searchRadius),
      sim(sim) {}

double InverseWeightedMotion::GetClosestDistance(
    Vector3 pos, const std::string& entityType) const {
  if (sim == nullptr) {
    return -1.0;
  }

  const std::string normalizedType = ToLower(entityType);
  double closestDistance = std::numeric_limits<double>::infinity();

  for (IEntity* entity : sim->GetEntities()) {
    if (GetEntityTypeName(entity) != normalizedType) {
      continue;
    }

    Vector3 entityPos(entity->GetPosition()[0], entity->GetPosition()[1],
                      entity->GetPosition()[2]);
    double distance = (entityPos - pos).Length();

    if (distance < 1e-6) {
      continue;
    }
    if (searchRadius > 0.0 && distance > searchRadius) {
      continue;
    }
    if (distance < closestDistance) {
      closestDistance = distance;
    }
  }

  if (closestDistance == std::numeric_limits<double>::infinity()) {
    return -1.0;
  }
  return closestDistance;
}

std::vector<double> InverseWeightedMotion::GetWeights(Vector3 pos) const {
  std::vector<double> weights(motions.size(), 0.0);

  const std::size_t count = std::min(motions.size(), entityTypes.size());
  double totalWeight = 0.0;

  for (std::size_t i = 0; i < count; ++i) {
    double distance = GetClosestDistance(pos, entityTypes[i]);
    if (distance > 0.0) {
      weights[i] = 1.0 / distance;
      totalWeight += weights[i];
    }
  }

  if (totalWeight <= 0.0 && !motions.empty()) {
    return std::vector<double>(motions.size(), 1.0 / motions.size());
  }

  for (double& weight : weights) {
    weight /= totalWeight;
  }

  return weights;
}
