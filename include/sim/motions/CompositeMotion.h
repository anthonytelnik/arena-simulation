#ifndef COMPOSITE_MOTION_H
#define COMPOSITE_MOTION_H

#include "IMotion.h"

class CompositeMotion: public IMotion {
  public:
  CompositeMotion() {}
  ~CompositeMotion() = default;

  void Update(double dt, Vector3 vel, Vector3 pos, Vector3& outPos, Vector3& outVel) override;

  private:
  
};
#endif