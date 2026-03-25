#ifndef AROUND_MOTION_H
#define AROUND_MOTION_H

#include "IMotion.h"

class AroundMotion: public IMotion {
  public:
    AroundMotion(Vector3 center, double radius, double vel)
      : center(center), centerRadius(radius), velocity(vel), angle(0.0) {}

    void Update(double dt, Vector3 vel, Vector3 pos, Vector3& outPos, Vector3& outVel) override;

    private:
      Vector3 center;
      double centerRadius;
      double velocity;
      double angle;
};
#endif