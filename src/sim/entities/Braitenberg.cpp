/**
 * @file Braitenberg.cpp
 * 
 * @author Bailey Loso
 */
#include "sim/entities/Braitenberg.h"

#include "sim/motions/BraitenbergMotion.h"

Braitenberg::Braitenberg(Vector3 pos, Vector3 dir, double rad, double arenaWidth, double arenaHeight, const json& motion, const SimulationModel *sim):
   velocity(dir) {
        SetType<Braitenberg>("bv");

        this->pos = pos;
        this->dir = dir;
        this->radius = rad;
        SetMotion(new BraitenbergMotion(rad, arenaWidth, arenaHeight, pos, dir,
                                        motion["type"], motion["maxSpeed"], sim));
    }


void Braitenberg::Update(double dt) {
    if (motion == nullptr) {
        return;
    }

    Vector3 outVel;
    Vector3 outPos;
    motion->Update(dt, velocity, pos, outVel, outPos);
    velocity = outVel;
    pos = outPos;
    if (velocity.Length() > 0.0) {
        dir = velocity.Normalized();
    }
}
