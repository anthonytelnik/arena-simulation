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

LightSensor::LightSensor(SimulationModel *simulationModel, Braitenberg *host, char side):
    simulationModel(simulationModel),
    host(host),
    side(side) {}

double LightSensor::GetReading() {
    // Calculate current position
    const double *hostPositionArray = host->GetPosition();
    Vector3 hostPosition = Vector3(hostPositionArray[0], hostPositionArray[1], hostPositionArray[2]);
    double dAngle = 40 * (side == 'r' ? -1 : 1) * M_PI / 180;
    const double *angleArray = host->GetDirection();
    Vector3 hostDirection = Vector3();
    double dx = cos(dAngle) * host->GetRadius();
    double dy = sin(dAngle) * host->GetRadius();
    Vector3 dPos = Vector3(dx, dy, 0);
    Vector3 pos = hostPosition + pos;

    // Get all lights
    double closestDistance = -1;
    for (IEntity *entity : simulationModel->GetEntities()) {
        // TODO: replace with EntityBase.GetType
        Light *light = dynamic_cast<Light*>(entity);
        if (light) {





            // double lightPos[] = light->GetPosition();
            // Vector3 lightVec = Vector3(lightPos[0], lightPos[1], lightPos[2]);
            // double distance = (lightVec - pos).Length();
        }
    }

    // Find the closest light

    // Return sensor reading
}