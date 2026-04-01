#ifndef INVERSE_WEIGHTED_MOTION_H_
#define INVERSE_WEIGHTED_MOTION_H_

/**
 * @file InverseWeightedMotion.h
 */

#include <vector>

#include "sim/motions/CompositeMotion.h"

/**
 * @brief TODO it's in progress
 */
class InverseWeightedMotion: public CompositeMotion {
    public:
        InverseWeightedMotion(std::vector<IMotion*> motions): CompositeMotion(motions) {}
        ~InverseWeightedMotion() = default;
};

#endif