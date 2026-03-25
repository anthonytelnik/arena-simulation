#ifndef DEFAULT_MOVEMENT_H
#define DEFAULT_MOVEMENT_H

#include "IMotion.h"

class DefaultMovement: public IMotion {
  public:
    DefaultMovement();
    ~DefaultMovement() = default;

    /**
     * @brief Entities with the Default motion do not move,
     * so Update() should do nothing.
     */
    void Update() { return; }
};
#endif