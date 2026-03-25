#ifndef SIM_MOTIONS_DEFAULT_MOTION_H_
#define SIM_MOTIONS_DEFAULT_MOTION_H_

#include "sim/motions/IMotion.h"

class DefaultMotion : public IMotion {
 public:
  void Update(double dt, Vector3 vel, Vector3 pos, Vector3 &outVel, Vector3 &outPos) override;
};

#endif

