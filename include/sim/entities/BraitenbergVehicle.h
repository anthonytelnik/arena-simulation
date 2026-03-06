/**
 * @file BraitenbergVehicle.h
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
     * @param pos The bv's initial position
     * @param dir The bv's initial direction
     * @param rad This entity's radius
     * @param arenaWidth The width of the containing arena
     * @param arenaHeight The width of the containing arena
     * @param motion Json data about this entity's motion
     * @param sim The containing simulation model
     */
    Braitenberg(Vector3 pos, Vector3 dir, double rad, double arenaWidth, double arenaHeight, const json& motion, const SimulationModel *sim);

   /**
    * @brief Update the Braitenberg robot over time
    * @param dt A time delta since the last call to update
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
        double arenaHeight;
        double arenaWidth;
        double collisionTime;
        bool collisionMode;
        std::string motion;
};

#endif