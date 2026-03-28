/**
 * @file Energy.h
 * 
 * @author Anthony Telnik
 */

#ifndef ENERGY_H_
#define ENERGY_H_

#include "Light.h"

/**
 * @brief Defines a light entity in the arena.
 */
class Energy : public Light {
    public:
        /**
         * @brief Initialize the energy with motion behavior.
         */
        Energy(Vector3 pos, Vector3 dir, double radius, IMotion *motion);
};

#endif