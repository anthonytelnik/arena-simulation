/**
 * @file Sensor.cpp
 * 
 * @author Eric Kugel
 */

#include "sim/entities/Sensor.h"
#include "sim/SimulationModel.h"
#include "sim/entities/Light.h"

Sensor::Sensor(const SimulationModel *simulationModel, char side):
    simulationModel(simulationModel),
    side(side) {}