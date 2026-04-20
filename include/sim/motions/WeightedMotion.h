#ifndef WEIGHTED_MOTION_H_
#define WEIGHTED_MOTION_H_

/**
 * @file WeightedMotion.h
 */

#include <vector>

#include "sim/motions/CompositeMotion.h"

/**
 * @brief Abstract base class for composite motions to decide motions based on
 * different weightages.
 */
class WeightedMotion : public CompositeMotion {
 public:
  /**
   * @brief Constructs a weighted motion strategy.
   *
   * @param motions All motions involved in this composition.
   */
  explicit WeightedMotion(const std::vector<IMotion*>& motions)
      : CompositeMotion(motions) {}

  ~WeightedMotion() override = default;

  /**
   * @brief Updates an entity by applying each child motion in order with a
   * weighted timestep.
   *
   * @param dt The time since the last update
   * @param vel The entity's current velocity
   * @param pos The entity's current position
   * @param outVel The entity's velocity after this update
   * @param outPos The entity's position after this update
   */
  void Update(double dt, Vector3 vel, Vector3 pos, Vector3& outVel,
              Vector3& outPos) override;

 protected:
  /**
   * @brief Returns the weight for each child motion.
   *
   * @param pos The entity's current position.
   * @return One weight per child motion.
   */
  virtual std::vector<double> GetWeights(Vector3 pos) const = 0;
};

#endif
