/**
 * @file Sensor.h
 * 
 * @author Eric Kugel
 */

#ifndef LIGHT_SENSOR_H
#define LIGHT_SENSOR_H

#include "sim/entities/EntityBase.h"
#include "sim/SimulationModel.h"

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
         * @param hostPosition The position vector of the Braitenberg vehicle.
         * @param hostDirection The direction vector of the Braitenberg vehicle.
         * @param hostRadius The radius of the Braitenberg vehicle.
         */
        template<typename T>
        double GetReading(Vector3 hostPosition, Vector3 hostDirection, double hostRadius);
    private:
        const SimulationModel *simulationModel;
        char side; 
};

#endif