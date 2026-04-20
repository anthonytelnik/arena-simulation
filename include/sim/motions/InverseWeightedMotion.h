#ifndef INVERSE_WEIGHTED_MOTION_H_
#define INVERSE_WEIGHTED_MOTION_H_

/**
 * @file InverseWeightedMotion.h
 */

#include <string>
#include <vector>

#include "sim/SimulationModel.h"
#include "sim/motions/WeightedMotion.h"

/**
 * @brief Weighted motion that uses inverse distance to nearby entity types.
 */
class InverseWeightedMotion : public WeightedMotion {
 public:
  /**
   * @brief Initialize an inverse weighted motion.
   * @param motions A list of motions to weight.
   * @param entityTypes A list of entity types to check distance to for
   * weighting.
   * @param searchRadius The radius around the robot to check for entities.
   * @param sim A reference to the simulation model.
   */
  InverseWeightedMotion(const std::vector<IMotion*>& motions,
                        const std::vector<std::string>& entityTypes,
                        double searchRadius, const SimulationModel* sim);

  ~InverseWeightedMotion() override = default;

 protected:
  std::vector<double> GetWeights(Vector3 pos) const override;

 private:
  double GetClosestDistance(Vector3 pos, const std::string& entityType) const;

  std::vector<std::string> entityTypes;
  double searchRadius;
  const SimulationModel* sim;
};

#endif
