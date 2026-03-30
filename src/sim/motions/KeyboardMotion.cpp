#include "sim/motions/KeyboardMotion.h"

void KeyboardMotion::Update(double dt, Vector3 vel, Vector3 pos, Vector3 &outVel, Vector3 &outPos) {
    outVel = vel;
    outPos = pos;

    auto isPressed = [this](const std::string& key) {
        if (!input) {
            return false;
        }
        auto keyState = input->find(key);
        if (keyState == input->end()) {
            return false;
        }
        return keyState->second;
    };

    bool forwardsPressed = isPressed(this->forwards);
    bool rightPressed = isPressed(this->right);
    bool leftPressed = isPressed(this->left);
    bool backwardsPressed = isPressed(this->backwards);

    // to cancel out when a user is say pressing a and s at the same time
    int linInput = static_cast<int>(forwardsPressed) - static_cast<int>(backwardsPressed);
    int horizontalInput = static_cast<int>(rightPressed) - static_cast<int>(leftPressed);

    int dy = linInput;
    int dx = horizontalInput;
    Vector3 dir = Vector3(dx, dy, 0);
    if (dy != 0 || dx != 0)
        dir = dir.Normalized();

    outVel = dir * speed;

    // Euler Integration: Integrate position based on the velocity.
    outPos = pos + outVel * dt;

    if (outPos[0] > arenaWidth - radius) {
        outPos[0] = arenaWidth - radius;
    }
    if (outPos[0] < radius) {
        outPos[0] = radius;
    }
    if (outPos[1] > arenaHeight - radius) {
        outPos[1] = arenaHeight - radius;
    }
    if (outPos[1] < radius) {
        outPos[1] = radius;
    }
}
