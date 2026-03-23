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
    Light(Vector3 pos, Vector3 dir, double radius, const json& motion);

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
    std::string motionType;
    // Back and fourth motion
    Vector3 p1;
    Vector3 p2;
    bool toP2 = true;

    // Circular motion
    Vector3 center;
    double centerRadius = 0.0;
    double speed = 0.0;
    double angle = 0.0;

};

#endif