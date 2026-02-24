/**
 * @file Braitenberg.cpp
 * 
 * @author Bailey Loso
 */
#include "sim/entities/Braitenberg.h"
#include <iostream>

Braitenberg::Braitenberg(Vector3 pos, Vector3 dir, double rad, double arenaWidth, double arenaHeight, const json& motion, const SimulationModel *sim):
   velocityLeft(1.0), velocityRight(1.0), velocity(1.0, 1.0, 0.0),
    arenaWidth(arenaWidth), arenaHeight(arenaHeight),
    collisionMode(false), collisionTime(0.0), motion(motion["type"]), ddk(rad, pos, dir), leftSensor(sim, 'l'), rightSensor(sim, 'r') {
        SetType<Braitenberg>("bv");

        if (motion.contains("maxSpeed")) {
            this->maxSpeed = motion["maxSpeed"];
        }

        // Update EntityBase inherited variables
        this->pos = pos;
        this->dir = dir;
        this->radius = rad;
    }


void Braitenberg::Update(double dt) {
    collisionTime += dt;

    // Check if the BV has collided with the wall
    if (pos[0] > arenaWidth - radius || pos[1] > arenaHeight - radius ||
        pos[0] < radius || pos[1] < radius) {
            collisionMode = true;
            collisionTime = 0.0;

            velocityLeft = velocityLeft * -1.0;
            velocityRight = velocityRight * -1.0;
            ddk.Update(dt, velocityLeft, velocityRight, pos, velocity);
            dir = dir.Normalized();
            ddk.SetDirection(dir);
            return;
    }

    // Rotate the BV 45 degrees 2 seconds after a wall collision.
    if (collisionMode && collisionTime > 1.0) {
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
        else if (motion == "aggression" || motion == "agression") {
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