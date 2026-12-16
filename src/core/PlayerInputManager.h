#pragma once

#include <common/InputManager.h>
#include <engine/common/CameraSwitcher.h>
#include <lib/di/Resolver.h>
#include <model/vehicle/Vehicle.h>

class PlayerInputManager : public Object {

    InputManager& _inputManager;
    CameraSwitcher& _cameraSwitcher;

public:
    static PlayerInputManager* resolve(Resolver& resolver) {
        return new PlayerInputManager(
            resolver.resolve<InputManager>(),
            resolver.resolve<CameraSwitcher>());
    }

    PlayerInputManager(
        InputManager& inputManager,
        CameraSwitcher& cameraSwitcher);

    void update(Vehicle& vehicle, float dt);

private:
    float getOptimalThrottleRatio(Vehicle& vehicle);
    float getOptimalBrakeRatio(Vehicle& vehicle);
};
