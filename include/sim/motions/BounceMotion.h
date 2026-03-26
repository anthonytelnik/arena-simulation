#ifndef BOUNCE_MOTION_H
#define BOUNCE_MOTION_H

#include "IMotion.h"

class BounceMotion: public IMotion {
  public:
    BounceMotion() {}
    ~BounceMotion() = default;

    void Update(double dt, Vector3 vel, Vector3 pos, Vector3& outPos, Vector3& outVel) override;

  private:
  
};
#endif
