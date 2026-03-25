#ifndef COMPOSITE_MOTION_H
#define COMPOSITE_MOTION_H

#include "IMotion.h"

class CompositeMotion: public IMotion {
  public:
    /**
     * @brief Constructs a Composite motion strategy.
     * 
     * @param motions All motions involved in this composition.
     */
    CompositeMotion(std::vector<IMotion*> motions): motions(motions) {}
    ~CompositeMotion() = default;

    /**
     * @brief Updates an entity's motion based on a composite strategy. Each call
     * to this update function uses the next motion strategy in motions.
     * 
     * @param dt The time since the last update
     * @param vel The entity's current velocity
     * @param pos The entity's current position
     * @param outVel The entity's velocity after this update
     * @param outPos The entity's position after this update
     */
    void Update(double dt, Vector3 vel, Vector3 pos, Vector3& outPos, Vector3& outVel) override;

  protected:
    std::vector<IMotion*> motions;
    int currentIndex = 0;
};
#endif