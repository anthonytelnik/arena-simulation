#include "sim/motions/BraitenbergMotion.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>

static std::string ToLower(std::string value) {
    for (char &c : value) {
        c = std::tolower(static_cast<unsigned char>(c));
    }
    return value;
}

BraitenbergMotion::BraitenbergMotion(
    double radius,
    double arenaWidth,
    double arenaHeight,
    std::string behavior,
    std::string target,
    double maxSpeed,
    double speed,
    const SimulationModel *sim
)
    : radius(radius),
      behavior(behavior),
      arenaWidth(arenaWidth),
      arenaHeight(arenaHeight),
      maxSpeed(maxSpeed),
      leftSensor(sim, 'l'),
      rightSensor(sim, 'r'),
      differentialDrive(radius, speed) {
    this->speed = speed;
    std::string normalized = ToLower(target);
    std::size_t dash = normalized.find('-');
    if (dash == std::string::npos) {
        targetType = "light";
    } else {
        targetType = normalized.substr(dash + 1);
    }
}

double BraitenbergMotion::GetReading(Sensor &sensor, Vector3 pos, Vector3 dir) const {
    if (targetType == "light") {
        return sensor.GetReading<Light>(pos, dir, radius);
    }
    if (targetType == "energy") {
        return sensor.GetReading<Energy>(pos, dir, radius);
    }
    if (targetType == "water") {
        return sensor.GetReading<Water>(pos, dir, radius);
    }
    if (targetType == "robot") {
        return sensor.GetReading<Robot>(pos, dir, radius);
    }
    return sensor.GetReading<Light>(pos, dir, radius);
}

void BraitenbergMotion::UpdateWheelVelocities(Vector3 pos, Vector3 dir) {
    if (behavior == "explore") {
        leftVelocity = std::min(1.0 / GetReading(rightSensor, pos, dir), maxSpeed);
        rightVelocity = std::min(1.0 / GetReading(leftSensor, pos, dir), maxSpeed);
    } else if (behavior == "love") {
        leftVelocity = std::min(1.0 / GetReading(leftSensor, pos, dir), maxSpeed);
        rightVelocity = std::min(1.0 / GetReading(rightSensor, pos, dir), maxSpeed);
    } else if (behavior == "fear") {
        leftVelocity = std::min(GetReading(leftSensor, pos, dir), maxSpeed);
        rightVelocity = std::min(GetReading(rightSensor, pos, dir), maxSpeed);
    } else if (behavior == "aggression" || behavior == "agression") {
        leftVelocity = std::min(GetReading(rightSensor, pos, dir), maxSpeed);
        rightVelocity = std::min(GetReading(leftSensor, pos, dir), maxSpeed);
    } else if (behavior != "default") {
        std::cout << "Invalid Braitenberg robot type." << std::endl;
    }
}

void BraitenbergMotion::Update(double dt, Vector3 vel, Vector3 pos, Vector3 &outVel, Vector3 &outPos) {
    collisionTime += dt;
    outVel = vel;
    outPos = pos;

    Vector3 dir = vel.Length() > 0 ? vel.Normalized() : Vector3(-1, 0, 0);

    if (pos[0] > arenaWidth - radius || pos[1] > arenaHeight - radius ||
        pos[0] < radius || pos[1] < radius) {
        collisionMode = true;
        collisionTime = 0.0;
        leftVelocity *= -1.0;
        rightVelocity *= -1.0;
        differentialDrive.SetWheelVelocities(leftVelocity, rightVelocity);
        differentialDrive.Update(dt, vel, pos, outVel, outPos);
        // if (outVel.Length() > 0.0) {
        //     dir = outVel.Normalized();
        //     differentialDrive.SetDirection(dir);
        // }
        return;
    }

    if (collisionMode && collisionTime > 1.0) {
        collisionMode = false;
        double angle = M_PI / 4.0;
        double dx = dir[0] * std::cos(angle) - dir[1] * std::sin(angle);
        double dy = dir[0] * std::sin(angle) + dir[1] * std::cos(angle);
        dir[0] = dx;
        dir[1] = dy;
        dir = dir.Normalized();
        differentialDrive.SetDirection(dir);
    }

    if (!collisionMode) {
        UpdateWheelVelocities(pos, dir);
    }

    differentialDrive.SetWheelVelocities(leftVelocity, rightVelocity);
    differentialDrive.Update(dt, vel, pos, outVel, outPos);
    // if (outVel.Length() > 0.0) {
    //     // dir = outVel.Normalized();
    //     // differentialDrive.SetDirection(dir);
    // }
}
