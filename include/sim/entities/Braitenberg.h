/**
 * @file Braitenberg.h
 * 
 * @author Bailey Loso
 */

#ifndef BRAITENBERG_H_
#define BRAITENBERG_H_

#include "sim/entities/LightSensor.h"
#include "sim/entities/EntityBase.h"
#include "sim/physics/DifferentialDriveKinematics.h"
#include "sim/SimulationModel.h"


/**
 * @brief Defines a Braitenberg robot that moves based on light inputs
 */
class Braitenberg: public EntityBase {
    public: 

    /**
     * @brief Initialize a Braitenberg robot with a behavior.
     */
    Braitenberg(Vector3 pos, Vector3 dir, double rad, double arenaWidth, double arenaHeight, const json& motion, const SimulationModel *sim);

   /**
    * @brief Update the Braitenberg robot over time
    * @param dt A time delta since the last call to update
    * @bug It registers that a wall collision happened, but they still
    *      travel through the wall.
    */
    void Update(double dt);

    private:
        DifferentialDriveKinematics ddk;
        LightSensor leftSensor;
        LightSensor rightSensor;
        Vector3 velocity;
        double maxSpeed;
        double velocityLeft;
        double velocityRight;
        // double radius;
        double arenaHeight;
        double arenaWidth;
        double collisionTime;
        bool collisionMode;
        std::string motion;
};

#endif