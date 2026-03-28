#ifndef DIFFERENTIAL_DRIVE_MOTION_H_
#define DIFFERENTIAL_DRIVE_MOTION_H_

/**
 * @file DifferentialDriveMotion.h
 */

#include "sim/motions/IMotion.h"
#include "sim/physics/DifferentialDriveKinematics.h"

/**
 * @brief Differential drive motion adapter.
 */
class DifferentialDriveMotion : public IMotion {
    public:
        /**
         * @brief constructor for the ddk motion.
         * 
         * @param radius radius of robot.
         * @param pos vec3 pos of robot.
         * @param dir vec3 heading dir of robot.
         */
        DifferentialDriveMotion(double radius, double speed)
            : ddk(radius, 
                Vector3(300, 300, 0), 
                Vector3(0, -1, 0)) {
                this->speed = speed;
            }

        /**
         * @brief Sets wheel velocities.
         * 
         * @param left left wheel vel.
         * @param right right wheel vel.
         */
        void SetWheelVelocities(double left, double right);
        /**
         * @brief sets direction.
         * 
         * @param dir vec3 heading dir.
         */
        void SetDirection(Vector3 dir);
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
        DifferentialDriveKinematics ddk;
        double leftVelocity = 0.0;
        double rightVelocity = 0.0;
};

#endif
