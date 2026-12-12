#include <common/constants.h>
#include <engine/world/GameWorldUpdater.h>

GameWorldUpdater::GameWorldUpdater(
    PlayerInputManager& playerInputManager,
    VehicleUpdater& vehicleUpdater,
    GameObjectVisibilityUpdater& gameObjectVisibilityUpdater,
    CameraSwitcher& cameraSwitcher,
    VehicleDebuger& vehicleDebuger) :
    _playerInputManager(playerInputManager),
    _vehicleUpdater(vehicleUpdater),
    _gameObjectVisibilityUpdater(gameObjectVisibilityUpdater),
    _cameraSwitcher(cameraSwitcher),
    _vehicleDebuger(vehicleDebuger) {
}

void GameWorldUpdater::update(GameWorld& gameWorld) {
    const float dt = CommonConstants::modelDeltaTimeSec;
    _playerInputManager.update(gameWorld.getPlayerVehicle());
    _vehicleUpdater.updateVehicles(gameWorld.getAllVehicles());
    // TODO в будущем сделать цикл по всем камерам
    Camera& camera = gameWorld.getCamera();
    camera.update(gameWorld.getPlayerVehicle());
    _gameObjectVisibilityUpdater.updateVisibility(
        gameWorld.getSegmentTree().getRoot(), gameWorld.getAllVehicles(), camera, output gameWorld.getObjectVisibility());
    _cameraSwitcher.update(dt);
    _cameraSwitcher.changeViewForReverseGear(gameWorld.getPlayerVehicle());
    _vehicleDebuger.printDebugInfo(gameWorld.getPlayerVehicle());
}
