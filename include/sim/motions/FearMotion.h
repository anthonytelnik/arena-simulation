#ifndef FEAR_MOTION_H
#define FEAR_MOTION_H

#include "sim/motions/IMotion.h"

class FearMotion: public IMotion {
  public:
  FearMotion() {}
  ~FearMotion() = default;

  void Update(double dt, Vector3 vel, Vector3 pos, Vector3& outPos, Vector3& outVel) override;

  private:
  
};

#endif
