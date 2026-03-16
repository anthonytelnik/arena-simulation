/**
 * @file Sensor.cpp
 * 
 * @author Eric Kugel
 */

#include "sim/entities/Sensor.h"
#include "sim/SimulationModel.h"
#include "sim/entities/Light.h"

#include <vector>
#include <cmath>

Sensor::Sensor(const SimulationModel *simulationModel, char side):
    simulationModel(simulationModel),
    side(side) {}

template<typename T>
double Sensor::GetReading(Vector3 hostPosition, Vector3 hostDirection, double hostRadius) {
    // Calculate current position
    double hostAngle = hostDirection.GetDirectionRadians();
    double dAngle = (side == 'l' ? 40 : -40) * M_PI / 180;
    double dX = std::cos(hostAngle + dAngle) * hostRadius;
    double dY = std::sin(hostAngle + dAngle) * hostRadius;
    Vector3 dPos = Vector3(dX, dY, 0);
    Vector3 pos = hostPosition + dPos;

    // Find the closest T entity
    double closestDistance = -1;
    T *closestEntity = nullptr;
    for (IEntity *entity : simulationModel->GetEntities()) {
        // Only look at the T entities
        if (entity->IsType<T>()) {
            T *tEntity = entity->AsType<T>();
            double distance = (light->GetPositionVec() - pos).Length();
 
            // Check that it's not disguised
            if (typeid(T) == typeid(Energy)) {
                if (distance < tEntity->getRadius() * 5) {
                    continue;
                }
            } else if (typeid(T) == typeid(Predator)) {
                // TODO this will change depending on how we implement motion
                // if (tEntity->GetMotion()->GetType() != "aggressive") {
                //     continue;
                // }
            }

            // Check if this entity is closest
            if (closestDistance == -1 || distance < closestDistance) {
                closestDistance = distance;
                closestEntity = light;
            }
        }
    }

    // Return sensor reading
    if (!closestEntity) {
        return 0.0001;
    }

    // This is the formula from the spec, I think it would work better
    // if a sensor pointed more directly at the light reads a higher
    // value, but that's okay
    double reading = std::max(1800.0 / std::pow(1.08, closestDistance), 0.0001);

    // TODO test if this works with both energy and light or just light
    if (closestEntity->IsType<Light>()) {
        reading *= closestEntity->GetIntensity();
    }
    
    return reading;
}