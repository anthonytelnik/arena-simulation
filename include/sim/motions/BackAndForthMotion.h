#ifndef BACK_AND_FORTH_MOTION_H_
#define BACK_AND_FORTH_MOTION_H_

#include "sim/motions/IMotion.h"

class BackAndForthMotion : public IMotion {
    public:
        BackAndForthMotion(Vector3 p1, Vector3 p2, double speed)
            : p1(p1), p2(p2), speed(speed) {}

        void Update(double dt, Vector3 vel, Vector3 pos, Vector3 &outVel, Vector3 &outPos) override;

    private:
        Vector3 p1;
        Vector3 p2;
        double speed;
        bool toP2 = true;
};

#endif
