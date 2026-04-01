#ifndef AROUND_MOTION_H_
#define AROUND_MOTION_H_

/**
 * @file AroundMotion.h
 */

#include "sim/motions/IMotion.h"

/**
 * @brief Respresents a motion strategy that moves around a point in a circle.
 */
class AroundMotion : public IMotion {
    public:
        /**
         * @brief Constructor for the around motion.
         * 
         * @param center The point to rotate around.
         * @param radius The radius of the circle to follow about the center.
         * @param speed The speed at which to travel the circle.
         */
        AroundMotion(Vector3 center, double radius, double angle, double speed)
            : center(center), angle(angle), radius(radius) {
                this->speed = speed;
            }

        /**
         * @brief Updates an entity's motion based on this strategy.
         * 
         * @param dt The time since the last update
         * @param vel The entity's current velocity
         * @param pos The entity's current position
         * @param outVel The entity's velocity after this update
         * @param outPos The entity's position after this update
         */
        void Update(double dt, Vector3 vel, Vector3 pos, Vector3 &outVel, Vector3 &outPos) override;

    private:
        Vector3 center;
        double radius;
        double angle;
};

#endif
