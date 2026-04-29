/**
 * @file BraitenbergVehicle.cpp
 *
 * @author Bailey Loso
 */

#include "sim/entities/BraitenbergVehicle.h"

BraitenbergVehicle::BraitenbergVehicle(Vector3 pos, Vector3 dir, double radius,
                                       IMotion* motion,
                                       const ISimulationModel* sim,
                                       double capacity)
    : Robot(pos, dir, radius, motion, capacity, sim) {
  SetType<BraitenbergVehicle>("bv");
}
