#pragma once

#include <core/PlayerInputManager.h>
#include <debug/VehicleDebuger.h>
#include <engine/common/CameraSwitcher.h>
#include <engine/vehicle/VehicleUpdater.h>
#include <engine/world/GameObjectVisibilityUpdater.h>
#include <engine/world/WheelSmokeUpdater.h>
#include <engine/world/SkidmarkUpdater.h>
#include <lib/di/Resolver.h>
#include <lib/system.h>
#include <model/world/GameWorld.h>

class GameWorldUpdater : public Object {

    PlayerInputManager& _playerInputManager;
    VehicleUpdater& _vehicleUpdater;
    WheelSmokeUpdater& _wheelSmokeUpdater;
    SkidmarkUpdater& _skidmarkUpdater;
    GameObjectVisibilityUpdater& _gameObjectVisibilityUpdater;
    CameraSwitcher& _cameraSwitcher;
    VehicleDebuger& _vehicleDebuger;

public:
    static GameWorldUpdater* resolve(Resolver& resolver) {
        return new GameWorldUpdater(
            resolver.resolve<PlayerInputManager>(),
            resolver.resolve<VehicleUpdater>(),
            resolver.resolve<WheelSmokeUpdater>(),
            resolver.resolve<SkidmarkUpdater>(),
            resolver.resolve<GameObjectVisibilityUpdater>(),
            resolver.resolve<CameraSwitcher>(),
            resolver.resolve<VehicleDebuger>());
    }

    GameWorldUpdater(
        PlayerInputManager& playerInputManager,
        VehicleUpdater& vehicleUpdater,
        WheelSmokeUpdater& wheelSmokeUpdater,
        SkidmarkUpdater& skidmarkUpdater,
        GameObjectVisibilityUpdater& gameObjectVisibilityUpdater,
        CameraSwitcher& cameraSwitcher,
        VehicleDebuger& vehicleDebuger);

    void update(GameWorld& gameWorld);
};
