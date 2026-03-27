/**
 * @file Light.cpp
 * 
 * @author Anthony Telnik
 */

#define _USE_MATH_DEFINES
#include "sim/entities/Light.h"

#include <cmath>

#include "sim/motions/AroundMotion.h"
#include "sim/motions/BackAndForthMotion.h"
#include "sim/motions/DefaultMotion.h"

Light::Light(Vector3 pos, Vector3 dir, double radius, double speed, IMotion *motion) {

    // Sets type and type name of entity
    SetType<Light>("light");

    // Initialize variables
    // if(motionjson.contains("speed")){
    //     this->speed = motionjson["speed"];
    // }
    this->speed = speed;
    SetMotion(motion);

    // Vector3 p1;
    // Vector3 p2;
    // if(motionjson.contains("points")){
    //     json points = motionjson["points"];

    //     p1 = Vector3(points[0][0],
    //                 points[0][1],
    //                 points[0][2]);

    //     p2 = Vector3(points[1][0],
    //                 points[1][1],
    //                 points[1][2]);
    // }

    // Vector3 center;
    // if(motionjson.contains("center")) {
    //     json centerJson = motionjson["center"];

    //     center = Vector3(centerJson[0],
    //                     centerJson[1],
    //                     centerJson[2]);
    // }

    // double centerRadius = 0.0;
    // if(motionjson.contains("radius")) {
    //     centerRadius = motionjson["radius"];
    // }

    // if(motionjson["type"] == "back_and_forth") {
    //     SetMotion(new BackAndForthMotion(p1, p2, speed));
    // }
    // else if(motionjson["type"] == "around") {
    //     SetMotion(new AroundMotion(center, centerRadius, speed));
    // }
    // else {
    //     SetMotion(new DefaultMotion());
    // }

    this->dir = dir;
    this->pos = pos;
    this->radius = radius;
    vel = dir * speed;

}

double Light::GetIntensity() const {
    return (100.0 / radius);
}

void Light::Update(double dt){
    if (motion == nullptr) {
        return;
    }

    Vector3 outVel;
    Vector3 outPos;
    motion->Update(dt, vel, pos, outVel, outPos);
    vel = outVel;
    pos = outPos;

    if (vel.Length() > 0.0) {
        dir = vel.Normalized();
    }
}
