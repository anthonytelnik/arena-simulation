/**
 * @file LightSensor.cpp
 * 
 * @author Eric Kugel
 */

#include "sim/entities/LightSensor.h"
#include "sim/SimulationModel.h"
#include "sim/entities/Light.h"

#include <vector>
#include <cmath>

LightSensor::LightSensor(const SimulationModel *simulationModel, char side):
    simulationModel(simulationModel),
    side(side) {}

double LightSensor::GetReading(Vector3 hostPosition, Vector3 hostDirection, double hostRadius) {
    // Calculate current position
    double hostAngle = hostDirection.GetDirectionRadians();
    double dAngle = (side == 'l' ? 40 : -40) * M_PI / 180;
    double dX = std::cos(hostAngle + dAngle) * hostRadius;
    double dY = std::sin(hostAngle + dAngle) * hostRadius;
    Vector3 dPos = Vector3(dX, dY, 0);
    Vector3 pos = hostPosition + dPos;

    // Find the closest light
    double closestDistance = -1;
    Light *closestLight = nullptr;
    for (IEntity *entity : simulationModel->GetEntities()) {
        // Only look at the Light entities
        if (entity->IsType<Light>()) {
            Light *light = entity->AsType<Light>();
            // Check if this light is closest
            double distance = (light->GetPositionVec() - pos).Length();
            if (closestDistance == -1 || distance < closestDistance) {
                closestDistance = distance;
                closestLight = light;
            }
        }
    }

    // Return sensor reading
    if (!closestLight) {
        return 0.0001;
    }

    // This is the formula from the spec, I think it would work better
    // if a sensor pointed more directly at the light reads a higher
    // value, but that's okay
    return std::max(1800.0 / std::pow(1.08, closestDistance), 0.0001);
}