/**
 * @file Braitenberg.cpp
 * 
 * @author Bailey Loso
 */
#include "sim/entities/Braitenberg.h"

#include "sim/motions/BraitenbergMotion.h"

Braitenberg::Braitenberg(Vector3 pos, Vector3 dir, double rad, double arenaWidth, double arenaHeight, double capacity, const json& motionjson, const SimulationModel *sim)
                        : Robot(pos, dir, rad, arenaWidth, arenaHeight, capacity, motionjson, sim) {
        SetType<Braitenberg>("bv");

        this->pos = pos;
        this->dir = dir;
        this->radius = rad;
        this->capacity = capacity;
        SetMotion(new BraitenbergMotion(rad, arenaWidth, arenaHeight, pos, dir,
                                        motionjson["type"], motionjson["maxSpeed"], sim));
    }

void Braitenberg::Update(double dt) {
    Robot::Update(dt);
}
