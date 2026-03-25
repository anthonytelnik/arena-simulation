#ifndef BACK_AND_FORTH_MOTION_H
#define BACK_AND_FORTH_MOTION_H

#include "IMotion.h"

class BackAndForthMotion: public IMotion {
  public:
    BackAndForthMotion(json points): p1(points[0][0], points[0][1], points[0][2]),
    p2(points[1][0], points[1][1], points[1][2]), toP2(true) {}
    ~BackAndForthMotion() = default;
    void Update(double dt, Vector3 vel, Vector3 pos, Vector3& outVel, Vector3& outPos) override;
  
  private:
    Vector3 p1;
    Vector3 p2;
    bool toP2;
};
#endif