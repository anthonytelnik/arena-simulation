#ifndef BACK_AND_FORTH_MOTION_H_
#define BACK_AND_FORTH_MOTION_H_

/**
 * @file BackAndForthMotion.h
 */

#include "sim/motions/IMotion.h"

/**
 * @brief Motion strategy where the entity just goes back and forth between two points.
 */
class BackAndForthMotion : public IMotion {
    public:
        /**
         * @brief Constructor fo the back and forth motion.
         * 
         * @param p1 First point to start at and move back to later.
         * @param p2 The second point to move between.
         * @param speed the speed to move between the two points.
         */
        BackAndForthMotion(Vector3 p1, Vector3 p2, double speed)
            : p1(p1), p2(p2) {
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
        Vector3 p1;
        Vector3 p2;
        bool toP2 = true;
};

#endif
