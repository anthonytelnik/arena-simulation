
#ifndef AROUND_MOTION_H_
#define AROUND_MOTION_H_

#include "sim/motions/IMotion.h"

class AroundMotion : public IMotion {
    public:
        AroundMotion(Vector3 center, double radius, double speed)
            : center(center), radius(radius), speed(speed) {}

        void Update(double dt, Vector3 vel, Vector3 pos, Vector3 &outVel, Vector3 &outPos) override;

    private:
        Vector3 center;
        double radius;
        double speed;
        double angle = 0.0;
};

#endif

