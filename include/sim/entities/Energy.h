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
    Energy(Vector3 pos, Vector3 dir, double radius, const json& motion);

    /**
    * @brief Get the recharge amount at a given position and time delta.
    * @param robotPos The position of the robot to check for recharge.
    * @param dt A time delta since the last call to Update.
    * @return The amount of recharge the robot would receive at the given position and time delta.
    */
    double GetRechargeAtPosition(const Vector3& robotPos, double dt) const;
};

#endif