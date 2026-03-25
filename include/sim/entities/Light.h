/**
 * @file Light.h
 * 
 * @author Anthony Telnik
 */

#ifndef LIGHT_H_
#define LIGHT_H_

#include "EntityBase.h"

/**
 * @brief Defines a light entity in the arena.
 */
class Light : public EntityBase {
public:
    /**
     * @brief Initialize the light with motion behavior.
     */
    Light(Vector3 pos, Vector3 dir, double radius, const json& motionjson);

    /**
    * @brief Update the light over time.
    * @param dt A time delta since the last call to Update.
    */
    void Update(double dt);


    /**
     * @brief Give the intensity of the light
     * @return Light intensity value
     */
    double GetIntensity() const;

private:
    Vector3 vel;
};

#endif
