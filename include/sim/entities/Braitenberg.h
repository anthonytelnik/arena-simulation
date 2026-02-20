/**
 * @file Braitenberg.h
 */

#ifndef BRAITENBERG_H_
#define BRAITENBERG_H_

#include "sim/entities/LightSensor.h"
#include "sim/entities/Robot.h"

class Braitenberg: public Robot {
    private:
        LightSensor *leftSensor;
        LightSensor *rightSensor;
};

#endif