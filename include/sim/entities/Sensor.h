/**
 * @file Sensor.h
 * 
 * @author Eric Kugel
 */

#ifndef LIGHT_SENSOR_H
#define LIGHT_SENSOR_H

#include "sim/entities/EntityBase.h"
#include "sim/SimulationModel.h"
#include "sim/Vector3.h"
#include "sim/entities/Light.h"
#include "sim/entities/Robot.h"
#include "sim/entities/Energy.h"

#include <cmath>

/**
 * @brief Represents a sensor attached to a robot that is able to sense
 * any type of entity. However, some entities (like predators or energy) may be
 * disguised and unable to be sensed.
 */
class Sensor {
    public:
        /**
         * @brief Constructs a Sensor using the simulationModel to get access
         * to all entities' information. Pass side='l' if this is the left sensor,
         * or 'r' if this is the right sensor.
         * 
         * @param simulationModel The model this braitenberg vehicle is in.
         * @param side A character representing whether the sensor is on the
         * left ('l') or right ('r') side of the vehicle.
         */
        Sensor(const SimulationModel *simulationModel, char side);

        /**
         * @brief Gets the sensor reading of a specific entity type T. 
         * Returns a double greater than 0.
         * 
         * @param hostPosition The position vector of the BraitenbergVehicle vehicle.
         * @param hostDirection The direction vector of the BraitenbergVehicle vehicle.
         * @param hostRadius The radius of the BraitenbergVehicle vehicle.
         * @return A double greater than 0
         */
        template<typename T>
        double GetReading(Vector3 hostPosition, Vector3 hostDirection, double hostRadius) {
            /**
             * We need templated functions in the header unfortunately. Maybe if we use types as
             * arguments instead of as a template we can keep it in the cpp file. Just a tradeoff
             */
            
            // Calculate current position
            double hostAngle = hostDirection.GetDirectionRadians();
            double dAngle = (side == 'l' ? 40 : -40) * M_PI / 180;
            double dX = std::cos(hostAngle + dAngle) * hostRadius;
            double dY = std::sin(hostAngle + dAngle) * hostRadius;
            Vector3 dPos = Vector3(dX, dY, 0);
            Vector3 pos = hostPosition + dPos;

            // Find the closest correctly-typed entity
            double closestDistance = -1;
            IEntity *closestEntity = nullptr;
            for (IEntity *entity : simulationModel->GetEntities()) {
                if (entity->IsType<T>() ||
                    (typeid(T) == typeid(Light) && entity->IsType<Energy>()) ||
                    (typeid(T) == typeid(Robot) && (entity->GetName() == "bv" || entity->GetName() == "braitenberg")) ) {

                    const double *entityPos = entity->GetPosition();
                    Vector3 entityPosVec = Vector3(entityPos[0], entityPos[1], entityPos[2]);
                    double distance = (entityPosVec - pos).Length();

                    // If we are specifically looking for energy
                    if (typeid(T) == typeid(Energy)) {
                        Energy *energy = entity->AsType<Energy>();
                        if (energy && distance >= energy->GetRadius() * 5) {
                            continue;
                        }
                    }
                   
                    // Check if this entity is closest
                    if (closestDistance == -1 || distance < closestDistance) {
                        closestDistance = distance;
                        closestEntity = entity;
                    }
                }
            }

            double base = 0.01;
            // Return sensor reading
            if (!closestEntity) {
                return base;
            }

            // This is the formula from the spec, I think it would work better
            // if a sensor pointed more directly at the entity reads a higher
            // value, but that's okay
            double reading = std::max(1800.0 / std::pow(1.08, closestDistance), base);

            Light *light = closestEntity->AsType<Light>();
            Energy *energy = closestEntity->AsType<Energy>();
            if (light) {
                reading *= light->GetIntensity();
            } else if (energy) {
                reading *= energy->GetIntensity();
            }

            return reading;
        }
    private:
        const SimulationModel *simulationModel;
        char side;
};

#endif