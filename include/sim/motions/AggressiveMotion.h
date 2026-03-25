#ifndef AGGRESSIVE_MOTION_H
#define AGGRESSIVE_MOTION_H

#include "sim/motions/IMotion.h"

class AggressiveMotion: public IMotion {
  public:
  AggressiveMotion() {}
  ~AggressiveMotion() = default;

  void Update(double dt, Vector3 vel, Vector3 pos, Vector3& outPos, Vector3& outVel) override;

  private:
  
};

#endif
