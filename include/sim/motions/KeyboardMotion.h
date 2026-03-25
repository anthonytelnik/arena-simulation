#ifndef KEYBOARD_MOTION_H_
#define KEYBOARD_MOTION_H_

/**
 * @file KeyboardMotion.h
 */

#include <string>
#include <unordered_map>

#include "sim/motions/IMotion.h"

/**
 * @brief Motion strategy that uses the keyboard input to dictate what happens.
 */
class KeyboardMotion : public IMotion {
    public:
  
        
        ~KeyboardMotion() = default;
        /**
         * @brief Constructor for the keyboard controlled motion.
         * 
         * @param arenaWidth arena width.
         * @param arenaHeight arena height.
         * @param radius radius of entity.
         * @param forwards input key bound to forwards for motion.
         * @param right input key bound to right for motion.
         * @param backwards input key bound to backwards for motion.
         * @param left input key bound to left for motion.
         * @param input const pointer to input map that is used to query which keys are pressed.
         */
        KeyboardMotion(
            double arenaWidth,
            double arenaHeight,
            double radius,
            Vector3 dir,
            double speed,
            const std::string &forwards,
            const std::string &right,
            const std::string &backwards,
            const std::string &left,
            const std::unordered_map<std::string, bool>* input
        ): arenaWidth(arenaWidth), arenaHeight(arenaHeight), radius(radius),
        dir(dir), speed(speed),
        forwards(forwards), right(right), backwards(backwards), left(left),
        input(input) {}

        /**
         * @brief Updates an entity's motion based on this strategy.
         * 
         * @param dt The time since the last update
         * @param vel The entity's current velocity
         * @param pos The entity's current position
         * @param outVel The entity's velocity after this update
         * @param outPos The entity's position after this update
         */
        void Update(double dt, Vector3 vel, Vector3 pos, Vector3 &outVel, Vector3 &outPos) override;

    private:
        double arenaWidth;
        double arenaHeight;
        double radius;
        Vector3 dir;
        double speed;
        std::string forwards;
        std::string right;
        std::string backwards;
        std::string left;
        const std::unordered_map<std::string, bool>* input;
};

#endif