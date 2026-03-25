#ifndef IMOTION_H
#define IMOTION_H

#include "sim/Vector3.h"
#include "json.hpp"
using json = nlohmann::json;

/** 
 * @brief Defines an interface used by classes defining entity motion types 
*/
class IMotion {
  public:
    virtual ~IMotion() = default;

    /** 
     * @brief A virtual function used by derived movements to update an entity's position, velocity, and/or direction.
     * @param dt A time delta since the last call to update.
     * @param vel A velocity vector passed by value used to calculate the updated movements.
     * @param pos A position vector passed by value used to calculate the updated movements.
     * @param outPos A reference variable to an Entity's pos variable.
     * @param outVel A reference variable to an Entity's vel variable.
    */
    virtual void Update(double dt, Vector3 vel, Vector3 pos, Vector3& outVel, Vector3& outPos) = 0;

    /**
     * @brief A function to get the position vector from an entity's motion.
     */
    virtual Vector3 GetPos() const = 0;

    /**
     * @brief A function to get the velocity vector from an entity's motion.
     */
    virtual Vector3 GetVel() const = 0;
};

#endif