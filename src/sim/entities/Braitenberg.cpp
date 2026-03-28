/**
 * @file Braitenberg.cpp
 *
 * @author Bailey Loso
 */

#include "sim/entities/Braitenberg.h"

Braitenberg::Braitenberg(Vector3 pos, Vector3 dir, double radius, IMotion* motion,
                         const SimulationModel *sim, double capacity)
    : Robot(pos, dir, radius, motion, capacity, sim) {
  SetType<Braitenberg>("bv");
}
