#ifndef TESTMOTION_H_
#define TESTMOTION_H_

/**
 * @file TestMotion.h
 */

#include "sim/motions/IMotion.h"

/**
 * Trying to recreate the flickering bug
 */
class TestMotion: public IMotion {
    public:
        TestMotion(double speed) {
            this->speed = speed;
        }

        void Update(double dt, Vector3 vel, Vector3 pos, Vector3 &outVel, Vector3 &outPos) override {
            outVel = vel;
            outPos = pos + outVel * dt;
        }
};

#endif