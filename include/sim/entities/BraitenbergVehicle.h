/**
 * @file BraitenbergVehicle.h
 * @brief Declaration of the Braitenberg robot entity.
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
 * @brief Defines a Braitenberg robot that moves based on light inputs.
 * 
 * This robot uses two light sensors to detect nearby light sources and
 * changes its wheel velocities using differential drive
 * kinematics. Motion type can be changed through JSON.
 */
class BraitenbergVehicle: public EntityBase {
    public: 

    /**
     * @brief Initialize a Braitenberg robot with a behavior.
     * @param pos Initial position of the robot.
     * @param dir Initial direction of the robot.
     * @param rad Radius of the robot.
     * @param arenaWidth Width of the simulation arena.
     * @param arenaHeight Height of the simulation arena.
     * @param motion JSON object with the robot's motion behavior type.
     * @param sim Pointer to the simulation.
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