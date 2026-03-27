/**
 * @file EntityBase.cpp
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#include "sim/entities/EntityBase.h"

void EntityBase::Initialize() {
    static int count = 0;
    id = count;
    count++;
    SetType<EntityBase>("Entity");
    radius = 10.0;
    this->motion = motion;
}

EntityBase::EntityBase() {
    Initialize();
}

EntityBase::EntityBase(Vector3 pos, Vector3 dir, double radius, IMotion *motion){
    Initialize();
    this->pos = pos;
    this->dir = dir;
    this->radius = radius;
    this->motion = motion;
}

void EntityBase::SetMotion(IMotion* nextMotion) {
    motion = nextMotion;
}

void EntityBase::Update(double dt) {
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
