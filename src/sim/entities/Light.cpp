/**
 * @file Light.cpp
 * 
 * @author Anthony Telnik
 */

#define _USE_MATH_DEFINES
#include "sim/entities/Light.h"

#include <cmath>

Light::Light(Vector3 pos, Vector3 dir, double radius, const json& motion) {

    // Sets type and type name of entity
    SetType<Light>("light");

    // Initialize variables
    if(motion.contains("speed")){
        this->speed = motion["speed"];
    }

    if(motion.contains("points")){
        json points = motion["points"];

        p1 = Vector3(points[0][0],
                    points[0][1],
                    points[0][2]);

        p2 = Vector3(points[1][0],
                    points[1][1],
                    points[1][2]);
    }

    if(motion.contains("center")) {
        json centerJson = motion["center"];

        center = Vector3(centerJson[0],
                        centerJson[1],
                        centerJson[2]);
    }

    if(motion.contains("radius")) {
        centerRadius = motion["radius"];
    }

    this->motionType = motion["type"];
    this->dir = dir;
    this->pos = pos;
    this->radius = radius;

}

double Light::GetIntensity() const {
    return (100.0 / radius);
}

void Light::Update(double dt){
    if(motionType == "default"){
        //do nothing
        return;
    }
    else if(motionType == "back_and_forth"){
        // If going towards second point
        if(toP2 == true){
            // Movement to go to second point
            dir = (p2 - pos).Normalized();
            pos = pos + (dir * speed * dt);
            // Change direction if reaches second point
            if ((p2 - pos).Length() < 1.0) {
                toP2 = false;
            }
        }
        // If going towards first point
        else {
            // Movement to go to first point
            dir = (p1 - pos).Normalized();
            pos = pos + (dir * speed * dt);
            // Change direction if reaches first point
            if ((p1 - pos).Length() < 1.0) {
                toP2 = true;
            }
        }
    }
    else if(motionType == "around"){
        // To prevent divide by 0 errors
        if (centerRadius <= 0.0) return;
        // Circular motion calculations
        double omega = speed / centerRadius;
        // Positive speed means clockwise
        angle -= omega * dt;

        // Movement based on circular motion
        pos[0] = center[0] + centerRadius * cos(angle);
        pos[1] = center[1] + centerRadius * sin(angle);
        pos[2] = 0;

        // Update direction based on tangent
        dir = Vector3(-sin(angle), cos(angle), 0).Normalized();
    }
}