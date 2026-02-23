/**
 * @file Braitenberg.cpp
 * 
 * @author Bailey Loso and Anthony Telnik
 */
#include "sim/entities/Braitenberg.h"
#include <iostream>

Braitenberg::Braitenberg(Vector3 pos, Vector3 dir, double rad, double arenaWidth, double arenaHeight, const json& motion, const SimulationModel *sim):
   velocityLeft(1.0), velocityRight(1.0), velocity(1.0, 1.0, 0.0),
    arenaWidth(arenaWidth), arenaHeight(arenaHeight), maxSpeed(motion["maxSpeed"]),
    collisionMode(false), collisionTime(0.0), motion(motion["type"]), ddk(rad, pos, dir), leftSensor(sim, 'l'), rightSensor(sim, 'r') {
        SetType<Braitenberg>("bv");

        // Update EntityBase inherited variables
        this->pos = pos;
        this->dir = dir;
        this->radius = rad;
    }


void Braitenberg::Update(double dt) {
    collisionTime += dt;

    // Check if the BV has collided with the wall and clamps position in case of collision errors.
    ddk.Update(dt, velocityLeft, velocityRight, pos, velocity);
    bool collided = false;
    if (pos[0] > arenaWidth - radius) {
        pos[0] = arenaWidth - radius;
        collided = true;
    }
    if (pos[0] < radius) {
        pos[0] = radius;
        collided = true;
    }
    if (pos[1] > arenaHeight - radius) {
        pos[1] = arenaHeight - radius;
        collided = true;
    }
    if (pos[1] < radius) {
        pos[1] = radius;
        collided = true;
    }
    if (collided) {
        collisionMode = true;
        collisionTime = 0.0;
        velocityLeft *= -1.0;
        velocityRight *= -1.0;
        velocity = velocity * -1.0;
        // Re-sync the DDK so that the position is corrected after clamping
        ddk = DifferentialDriveKinematics(radius, pos, dir);
    }
    dir = dir.Normalized();
    ddk.SetDirection(dir);

    // Rotate the BV 45 degrees 0.5 seconds after a wall collision.
    if (collisionMode && collisionTime > 0.5) {
        collisionMode = false;
        double angle = M_PI / 4.0;
        double dx = dir[0] * std::cos(angle) - dir[1] * std::sin(angle);
        double dy = dir[0] * std::sin(angle) + dir[1] * std::cos(angle);
        dir[0] = dx;
        dir[1] = dy;
        dir = dir.Normalized();
        ddk.SetDirection(dir);
    }

    if (!collisionMode) {
        if (motion == "explore") {
        // std::cout << rightSensor.GetReading(this->pos, this->dir, radius) << std::endl;
            velocityLeft = std::min(1.0 / rightSensor.GetReading(this->pos, this->dir, radius), maxSpeed);
            velocityRight = std::min(1.0 / leftSensor.GetReading(this->pos, this->dir, radius), maxSpeed);
        }
        else if (motion == "love") {
            velocityLeft  = std::min(1.0 / leftSensor.GetReading(this->pos, this->dir, radius), maxSpeed);
            velocityRight  = std::min(1.0 / rightSensor.GetReading(this->pos, this->dir, radius), maxSpeed); 
        }
        else if (motion == "fear") {
            velocityLeft = std::min(leftSensor.GetReading(this->pos, this->dir, radius), maxSpeed);
            velocityRight = std::min(rightSensor.GetReading(this->pos, this->dir, radius), maxSpeed);
        }
        else if (motion == "aggression") {
            velocityLeft = std::min(rightSensor.GetReading(this->pos, this->dir, radius), maxSpeed);
            velocityRight = std::min(leftSensor.GetReading(this->pos, this->dir, radius), maxSpeed);
        }
        // BV shouldn't update if set to default.
        else if (motion == "default") {}
        else {
            std::cout << "Invalid Braitenberg robot type." << std::endl;
        }
    }
    ddk.Update(dt, velocityLeft, velocityRight, this->pos, velocity);
    dir = velocity.Normalized();
    ddk.SetDirection(this->dir);
    return;
}