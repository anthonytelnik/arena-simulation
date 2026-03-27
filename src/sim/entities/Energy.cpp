/**
 * @file Energy.cpp
 * 
 * @author Anthony Telnik
 */

#include "sim/entities/Energy.h"

Energy::Energy(Vector3 pos, Vector3 dir, double radius, IMotion *motion) 
    : Light(pos, dir, radius, motion) {
    // Sets type and type name of entity
    SetType<Energy>("energy");
}