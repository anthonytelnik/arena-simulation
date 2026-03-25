#ifndef DIFFERENTIAL_DRIVE_H
#define DIFFERENTIAL_DRIVE_H

#include "IMotion.h"

class DifferentialDriveMotion: public IMotion {
  public:
  DifferentialDriveMotion() {}
  ~DifferentialDriveMotion() = default;

  void Update(double dt, Vector3 vel, Vector3 pos, Vector3& outPos, Vector3& outVel) override;

  private:
  
};
#endif