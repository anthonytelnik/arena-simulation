/**
 * @file Braitenberg.cpp
 * 
 * @author Bailey Loso
 */
#include "sim/entities/Braitenberg.h"

#include "sim/motions/BraitenbergMotion.h"

Braitenberg::Braitenberg(Vector3 pos, Vector3 dir, double radius, IMotion *motion, const SimulationModel *sim)
    : EntityBase(pos, dir, radius, motion) {
        SetType<Braitenberg>("bv");
    }

// void Braitenberg::Update(double dt) {
//     if (motion == nullptr) {
//         return;
//     }

//     Vector3 outVel;
//     Vector3 outPos;
//     motion->Update(dt, velocity, pos, outVel, outPos);
//     velocity = outVel;
//     pos = outPos;
//     if (velocity.Length() > 0.0) {
//         dir = velocity.Normalized();
//     }
// }
