/**
 * @file BraitenbergVehicle.h
 *
 * @author Bailey Loso
 */

#ifndef BRAITENBERGVEHICLE_H_
#define BRAITENBERGVEHICLE_H_

#include "sim/entities/Robot.h"

class SimulationModel;

/**
 * @brief Defines a BraitenbergVehicle robot that moves based on light inputs
 */
class BraitenbergVehicle : public Robot {
 public:
  /**
   * @brief Initialize a BraitenbergVehicle robot with a behavior.
   */
  BraitenbergVehicle(Vector3 pos, Vector3 dir, double radius, IMotion* motion,
                     const ISimulationModel* sim, double capacity = 100.0);
};

#endif
