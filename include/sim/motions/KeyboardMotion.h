#ifndef KEYBOARD_MOTION_H
#define KEYBOARD_MOTION_H

#include "IMotion.h"

/**
 * @brief Defines movement for entities controlled by a keyboard
 */
class KeyboardMotion: public IMotion {
  public:
  KeyboardMotion() {}
  ~KeyboardMotion() = default;

  void Update(double dt, Vector3 vel, Vector3 pos, Vector3& outPos, Vector3& outVel) override;

  private:
};

#endif