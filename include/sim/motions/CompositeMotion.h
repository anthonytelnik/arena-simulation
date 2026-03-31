#ifndef COMPOSITE_H_
#define COMPOSITE_H_

/**
 * @file CompositeMotion.h
 */

#include "sim/motions/IMotion.h"
#include <vector>
#include <iostream>

/**
 * @brief Represents a motion strategy that includes many different motions, 
 * and calls the next motion's update each time its own update is called.
 */
class CompositeMotion: public IMotion {
    public:
        /**
         * @brief Constructs a Composite motion strategy.
         * 
         * @param motions All motions involved in this composition.
         */
        CompositeMotion(const std::vector<IMotion*> motions): motions(motions) {};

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
        void Update(double dt, Vector3 vel, Vector3 pos, Vector3 &outVel, Vector3 &outPos);

        std::vector<IMotion*> GetMotions() { return motions; }
    protected:
        const std::vector<IMotion*> motions;
        int currentIndex = 0;
};

#endif