#ifndef DEFAULT_MOVEMENT_H
#define DEFAULT_MOVEMENT_H

#include "IMotion.h"

class DefaultMovement: public IMotion {
  public:
    DefaultMovement() = default;
    ~DefaultMovement() = default;

    /**
     * @brief Entities with the Default motion do not move, so Update() should
     * do nothing.
     */
    void Update(double dt, Vector3 vel, Vector3 pos, Vector3& outVel, Vector3& outPos) override { return; }
};
#endif