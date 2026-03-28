#ifndef BOUNCE_MOTION_H
#define BOUNCE_MOTION_H

#include "IMotion.h"
#include <cmath>

/**
 * @brief The BounceMotion class is a motion strategy for entities with the "bounce" motion type.
 */
class BounceMotion: public IMotion {
  public:
  /**
   * @brief The constructor for the bounce motion.
   * 
   * @param radius The radius of the entity.
   * @param arenaWidth The width of the arena measured in pixels.
   * @param arenaHeight The height of the arena measured in pixels.
   * @param dir A reference to the entity's direction vector.
   * @param speed The speed of the entity.
   */
    BounceMotion(double radius, double arenaWidth, double arenaHeight, Vector3& dir, double speed): 
      radius(radius), arenaWidth(arenaWidth), arenaHeight(arenaHeight), dir(dir), speed(speed) {}

    ~BounceMotion() = default;

    /**
     * @brief Updates an entity's motion based on this strategy.
     * 
     * @param dt The time since the last update
     * @param vel The entity's current velocity
     * @param pos The entity's current position
     * @param outVel The entity's velocity after this update
     * @param outPos The entity's position after this update
     */
    void Update(double dt, Vector3 vel, Vector3 pos, Vector3& outVel, Vector3& outPos) override;

  private:
    double radius;
    double arenaWidth;
    double arenaHeight;
    double speed;
    Vector3& dir;
    const Vector3 borderRight = Vector3(-1, 0, 0);
    const Vector3 borderLeft = Vector3(1, 0, 0);
    const Vector3 borderTop = Vector3(0, -1, 0);
    const Vector3 borderBottom = Vector3(0, 1, 0);
};
#endif
