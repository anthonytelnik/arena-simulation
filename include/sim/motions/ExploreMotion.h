#ifndef EXPLORE_MOTION_H
#define EXPLORE_MOTION_H

#include "sim/motions/IMotion.h"

class ExploreMotion: public IMotion {
  public:
    ExploreMotion() {}
    ~ExploreMotion() = default;

    void Update(double dt, Vector3 vel, Vector3 pos, Vector3& outPos, Vector3& outVel) override;
};

#endif
