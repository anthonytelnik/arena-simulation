#ifndef BRAITENBERG_MOTION_H_
#define BRAITENBERG_MOTION_H_

/**
 * @file BraitenbergMotion.h
 */

#include <string>

#include "sim/SimulationModel.h"
#include "sim/entities/Energy.h"
#include "sim/entities/Light.h"
#include "sim/entities/Robot.h"
#include "sim/entities/Sensor.h"
#include "sim/motions/DifferentialDriveMotion.h"

/**
 * @brief Motion strategy for braitenberg vehicles.
 */
class BraitenbergMotion : public IMotion {
    public:
        /**
         * @brief Constructor for the braitenberg motion.
         * 
         * @param radius radius of robot.
         * @param arenaWidth width of the arena.
         * @param anenaHeight height of the arena.
         * @param pos position of the robot.
         * @param dir vec3 heading direction fo the robot.
         * @param behavior which braitenberg behavior to follow.
         * @param target which typename to follow.
         * @param maxSpeed maximum speed for motion.
         * @param sim const pointer to sim so we can find the sensors.
         */
        BraitenbergMotion(
            double radius,
            double arenaWidth,
            double arenaHeight,              
            Vector3 pos,
            Vector3 dir,
            std::string behavior,
            std::string target,
            double maxSpeed,
            double speed,
            const SimulationModel *sim
        );

        /**
         * @brief Updates an entity's motion based on a composite strategy. Each call
         * to this update function uses the next motion strategy in motions.
         * 
         * @param dt The time since the last update
         * @param vel The entity's current velocity
         * @param pos The entity's current position
         * @param outVel The entity's velocity after this update
         * @param outPos The entity's position after this update
         */
        void Update(double dt, Vector3 vel, Vector3 pos, Vector3 &outVel, Vector3 &outPos) override;

    private:
        /**
         * @brief gets a reading from sensor.
         * 
         * @param sensor sensor to get the reading from.
         * @param pos vec3 pos to get the reading from.
         */
        double GetReading(Sensor &sensor, Vector3 pos) const;
        /**
         * @brief Update wheel velocities.
         * 
         * @param pos vec3 pos of robot.
         */
        void UpdateWheelVelocities(Vector3 pos);

        double radius;
        double arenaWidth;
        double arenaHeight;
        std::string behavior;
        std::string targetType;
        double maxSpeed;
        Sensor leftSensor;
        Sensor rightSensor;
        DifferentialDriveMotion differentialDrive;
        Vector3 dir;
        double leftVelocity = 1.0;
        double rightVelocity = 1.0;
        bool collisionMode = false;
        double collisionTime = 0.0;
};

#endif
