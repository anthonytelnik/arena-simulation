#ifndef CHARGE_LEVEL_MOTION_H_
#define CHARGE_LEVEL_MOTION_H_

/**
 * @file ChargeLevelMotion.h
 */

#include <vector>

#include "sim/SimulationModel.h"
#include "sim/motions/WeightedMotion.h"

/**
 * @brief Weighted motion based on the robot's charge level.
 */
class ChargeLevelMotion : public WeightedMotion {
 public:
  /**
   * @brief Initialize a charge level motion.
   * @param motions A list of motions to weight.
   * @param thresholds A list of thresholds for each motion.
   * @param sim A reference to the simulation model.
   */
  ChargeLevelMotion(const std::vector<IMotion*>& motions,
                    const std::vector<double>& thresholds,
                    const ISimulationModel* sim);

  ~ChargeLevelMotion() override = default;

 protected:
  std::vector<double> GetWeights(Vector3 pos) const override;

 private:
  double GetChargeRatio(Vector3 pos) const;

  std::vector<double> thresholds;
  const ISimulationModel* sim;
};

#endif
