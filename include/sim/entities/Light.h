/**
 * @file Light.h
 * @brief Light entity class used in the simulation.
 *
 * @author Anthony Telnik
 */

#ifndef LIGHT_H_
#define LIGHT_H_

#include "EntityBase.h"

/**
 * @brief Defines a light entity in the arena.
 *
 * The Light class represents a movable light source that can follow
 * different motions such as back-and-forth or circular motion.
 */
class Light : public EntityBase {
 public:
  /**
   * @brief Makes a Light object with position, direction, size, and motion
   * behavior.
   *
   * @param pos Initial position of the light.
   * @param dir Initial direction of the light.
   * @param radius Radius of the light.
   * @param motion JSON object with the motion behavior.
   */
  Light(Vector3 pos, Vector3 dir, double radius, const json& motion);

  /**
   * @brief Update the light over time.
   * @param dt A time delta since the last call to Update.
   */
  void Update(double dt);

 private:
  std::string motionType;
  // Back and fourth motion
  Vector3 p1;
  Vector3 p2;
  bool toP2 = true;

  // Circular motion
  Vector3 center;
  double centerRadius = 0.0;
  double speed = 0.0;
  double angle = 0.0;
};

#endif