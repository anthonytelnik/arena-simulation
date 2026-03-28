/**
 * @file Braitenberg.cpp
 * 
 * @author Bailey Loso
 */

#include "sim/entities/Braitenberg.h"

Braitenberg::Braitenberg(Vector3 pos, Vector3 dir, double rad, IMotion* motion, const SimulationModel *sim)
                        : Robot(pos, dir, rad, motion) {
        SetType<Braitenberg>("bv");
    }