/**
 * @file Light.cpp
 * 
 * @author Anthony Telnik
 */

#define _USE_MATH_DEFINES
#include "sim/entities/Light.h"

#include <cmath>

#include "sim/motions/AroundMotion.h"
#include "sim/motions/BackAndForthMotion.h"
#include "sim/motions/DefaultMotion.h"

Light::Light(Vector3 pos, Vector3 dir, double radius, IMotion *motion)
    : EntityBase(pos, dir, radius, motion) {
    // Sets type and type name of entity
    SetType<Light>("light");
}

double Light::GetIntensity() const {
    return (100.0 / radius);
}