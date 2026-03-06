/**
 * @file LightSensor.h
 * 
 * @author Eric Kugel
 */

#ifndef LIGHT_SENSOR_H
#define LIGHT_SENSOR_H

#include "sim/entities/EntityBase.h"
#include "sim/SimulationModel.h"

/**
    @brief Represents a light sensor for Braitenberg vehicles that senses light entities.
*/
class LightSensor {
    public:
        /**
         * @brief Constructs a LightSensor using the simulationModel to get access
         * to light information. Pass side='l' if this is the left sensor,
         * or 'r' if this is the right sensor.
         *
         * @param simulationModel The model this braitenberg vehicle is in.
         * @param side A character representing whether the sensor is on the
         * left ('l') or right ('r') side of the vehicle.
         */
        LightSensor(const SimulationModel *simulationModel, char side);

        /**
         * @brief Gets the sensor reading. Returns a double greater than 0.
         * 
         * @param hostPosition The position vector of the Braitenberg vehicle.
         * @param hostDirection The direction vector of the Braitenberg vehicle.
         * @param hostRadius The radius of the Braitenberg vehicle.
         * @return A double greater than 0 representing the light strength.
         */
        double GetReading(Vector3 hostPosition, Vector3 hostDirection, double hostRadius);
    private:
        const SimulationModel *simulationModel;
        char side; 
};

#endif