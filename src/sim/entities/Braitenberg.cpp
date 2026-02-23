/**
 * @file Braitenberg.cpp
 * 
 * @author Bailey Loso
 */
#include "sim/entities/Braitenberg.h"
#include <iostream>

Braitenberg::Braitenberg(Vector3 pos, Vector3 dir, double rad, double arenaWidth, double arenaHeight, const json& motion, const SimulationModel *sim):
    velocityLeft(1.0), velocityRight(1.0), velocity(1.0, 1.0, 0.0),
    arenaWidth(arenaWidth), arenaHeight(arenaHeight), maxSpeed(motion["maxSpeed"]),
    collisionMode(false), collisionTime(0.0), motion(motion["type"]), ddk(rad, pos, dir), leftSensor(sim, 'l'), rightSensor(sim, 'r') {
        SetType<Braitenberg>("bv");
        this->pos = pos;
        this->dir = dir;

        this->radius = rad;
    }


void Braitenberg::Update(double dt) {
    collisionTime += dt;
    pos = pos + velocity * dt;

    // Check if the BV has collided with the wall
    if (pos[0] > arenaWidth - radius || pos[1] > arenaHeight - radius ||
        pos[0] < radius || pos[1] < radius) {
            collisionMode = true;
            collisionTime = 0.0;

            velocity = velocity * -1.0;
            pos = pos + velocity * dt;
    }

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
        velocityLeft = leftSensor.GetReading(this->pos, this->dir, radius);
        velocityRight = rightSensor.GetReading(this->pos, this->dir, radius);
    }
    else if (motion == "aggression" || motion == "agression") {
        velocityLeft = rightSensor.GetReading(this->pos, this->dir, radius);
        velocityRight = leftSensor.GetReading(this->pos, this->dir, radius);
    }
    // BV shouldn't update if set to default.
    else if (motion == "default") {}
    else {
        std::cout << "Invalid Braitenberg robot type." << std::endl;
    }
    ddk.Update(dt, velocityLeft, velocityRight, this->pos, velocity);
    dir = velocity.Normalized();
    ddk.SetDirection(this->dir);
    return;
}