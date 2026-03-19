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
class BraitenbergVehicle: public EntityBase {
    public: 

    /**
     * @brief Initialize a Braitenberg robot with a behavior.
     * @param pos initial position of robot.
     * @param dir initial direction of robot.
     * @param radius radius of robot.
     * @param arenaWidth width of arena.
     * @param arenaHeight height of arena.
     * @param motion json describing the motion.
     * @param sim const pointer to the simulation model.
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