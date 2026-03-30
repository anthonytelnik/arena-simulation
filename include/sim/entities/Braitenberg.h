/**
 * @file Braitenberg.h
 *
 * @author Bailey Loso
 */

#ifndef BRAITENBERG_H_
#define BRAITENBERG_H_

#include "sim/entities/Robot.h"

class SimulationModel;

/**
 * @brief Defines a Braitenberg robot that moves based on light inputs
 */
class Braitenberg : public Robot {
 public:
  /**
   * @brief Initialize a Braitenberg robot with a behavior.
   */
  Braitenberg(Vector3 pos, Vector3 dir, double radius, IMotion *motion,
              const SimulationModel *sim, double capacity = 100.0);
};

#endif
