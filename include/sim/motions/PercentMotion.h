#ifndef PERCENT_MOTION_H_
#define PERCENT_MOTION_H_

/**
 * @file PercentMotion.h
 */

#include <vector>

#include "sim/motions/WeightedMotion.h"

/**
 * @brief Weighted motion that uses percentages for each sub motion.
 */
class PercentMotion : public WeightedMotion {
  /**
   * @brief Initialize a percent motion.
   * @param motions A list of motions to weight.
   * @param percentages A list of percentages for each motion.
   */
 public:
  PercentMotion(const std::vector<IMotion*>& motions,
                const std::vector<double>& percentages);

  ~PercentMotion() override = default;

 protected:
  std::vector<double> GetWeights(Vector3 pos) const override;

 private:
  std::vector<double> percentages;
};

#endif
