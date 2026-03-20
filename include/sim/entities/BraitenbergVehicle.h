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
class BraitenbergVehicle: public EntityBase {
    public: 

    /**
     * @brief Initialize a Braitenberg robot with a behavior.
     * @param pos The initial position of the robot.
     * @param dir The initial direction of the robot.
     * @param rad The radius of the robot.
     * @param arenaWidth The width of the arena in the simulation.
     * @param arenaHeight The height of the arena in the simulation.
     * @param motion The behavior of the robot (e.g. "aggressive", "coward", "love", "explore").
     * @param sim A pointer to the simulation model containing the entity. Used to access light information for the sensors.
     */
    BraitenbergVehicle(Vector3 pos, Vector3 dir, double rad, double arenaWidth, double arenaHeight, const json& motion, const SimulationModel *sim);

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