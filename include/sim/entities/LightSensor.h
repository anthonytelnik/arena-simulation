/**
 * @file LightSensor.h
 * 
 * @author Eric Kugel
 */

#ifndef LIGHT_SENSOR_H
#define LIGHT_SENSOR_H

#include "sim/entities/Braitenberg.h"
#include "sim/entities/EntityBase.h"
#include "sim/SimulationModel.h"

class LightSensor {
    public:
        /**
         * Constructs a LightSensor using the simulationModel to get access
         * to light information. Pass host=this, side='l' if this is the left sensor,
         * or 'r' if this is the right sensor.
         */
        LightSensor(SimulationModel *simulationModel, Braitenberg *host, char side);

        /**
         * Gets the sensor reading.
         */
        double GetReading();
    private:
        SimulationModel *simulationModel;   
        Braitenberg *host;
        char side; 
};

#endif