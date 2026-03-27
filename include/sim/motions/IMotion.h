#ifndef IMOTION_H_
#define IMOTION_H_

/**
 * @file IMotion.h
 */

#include "sim/Vector3.h"
#include <string>

/**
 * @brief An interface for the motion strategy patterns.
 */
class IMotion {
    public:
        /**
         * @brief Updates an entity's motion based on this strategy.
         * 
         * @param dt The time since the last update
         * @param vel The entity's current velocity
         * @param pos The entity's current position
         * @param outVel The entity's velocity after this update
         * @param outPos The entity's position after this update
         */
        virtual void Update(double dt, Vector3 vel, Vector3 pos, Vector3 &outVel, Vector3 &outPos) = 0;

        /**
         * @brief Enables polymorphic destructors
         */
        virtual ~IMotion() {};

        /**
         * @brief Gets the motion's speed, defined by the json.
         * @return This motion's speed
         */
        double GetSpeed() const { return speed; }
    protected:
        double speed;
};

#endif