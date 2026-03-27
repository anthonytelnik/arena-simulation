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
    Light(Vector3 pos, Vector3 dir, double radius, IMotion *motion);

    /**
     * @brief Give the intensity of the light
     * @return Light intensity value
     */
    double GetIntensity() const;
};

#endif
