/**
 * @file Energy.cpp
 * 
 * @author Anthony Telnik
 */

#include "sim/entities/Energy.h"

Energy::Energy(Vector3 pos, Vector3 dir, double radius, const json& motion) : Light(pos, dir, radius, motion) {
    // Sets type and type name of entity
    SetType<Energy>("energy");

}

double Energy::GetRechargeAtPosition(const Vector3& robotPos, double dt) const {
    double dist = (robotPos - pos).Length();
    if (dist <= radius) {
        // Hard coded 100 for intensity for energy due to confusing docs
        return dt * (100.0) / 5.0;
    }
    return 0.0;
}