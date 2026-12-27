#include <common/Constants.h>
#include <engine/world/GameWorldUpdater.h>
#include <model/world/WorldSegment.h>

GameWorldUpdater::GameWorldUpdater(
    PlayerInputManager& playerInputManager,
    VehicleUpdater& vehicleUpdater,
    WheelSmokeUpdater& wheelSmokeUpdater,
    SkidmarkUpdater& skidmarkUpdater,
    GameObjectVisibilityUpdater& gameObjectVisibilityUpdater,
    CameraSwitcher& cameraSwitcher,
    VehicleDebuger& vehicleDebuger) :
    _playerInputManager(playerInputManager),
    _vehicleUpdater(vehicleUpdater),
    _wheelSmokeUpdater(wheelSmokeUpdater),
    _skidmarkUpdater(skidmarkUpdater),
    _gameObjectVisibilityUpdater(gameObjectVisibilityUpdater),
    _cameraSwitcher(cameraSwitcher),
    _vehicleDebuger(vehicleDebuger) {
}

void GameWorldUpdater::update(GameWorld& gameWorld) {
    const float dt = Constants::modelDeltaTimeSec;
    _playerInputManager.update(gameWorld.getPlayerVehicle(), dt);
    _vehicleUpdater.update(gameWorld.getAllVehicles(), dt);
    _wheelSmokeUpdater.update(gameWorld.getAllVehicles(), gameWorld.getSegmentCollection(), dt);
    _skidmarkUpdater.update(gameWorld.getAllVehicles(), gameWorld.getSegmentCollection());
    // TODO спрятать логику прохода по частицам в отдельный класс
    Collection<WorldSegment*>& segmentsWithParticles = gameWorld.getSegmentCollection().getSegmentsWithParticles();
    for (int i = 0; i < segmentsWithParticles.getCount(); i++) {
        segmentsWithParticles[i]->getWheelSmokeParticles().update(dt);
    }
    // TODO сделать цикл по камерам обоих игроков
    Camera& camera = gameWorld.getCamera();
    camera.update(gameWorld.getPlayerVehicle(), dt);
    _gameObjectVisibilityUpdater.updateVisibility(
        gameWorld.getSegmentTree().getRoot(), gameWorld.getAllVehicles(), camera, output gameWorld.getObjectVisibility());
    _cameraSwitcher.changeViewForReverseGear(gameWorld.getPlayerVehicle());
    _cameraSwitcher.update(dt);
    //_vehicleDebuger.printDebugInfo(gameWorld.getPlayerVehicle());
}
