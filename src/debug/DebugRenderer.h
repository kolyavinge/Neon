#pragma once

#include <lib/system.h>
#include <model/common/Camera.h>
#include <model/vehicle/Vehicle.h>
#include <model/world/GameObjectVisibility.h>
#include <model/world/GameWorld.h>
#include <model/world/WorldPrimitive.h>

class DebugRenderer : public Object {

    inline static const float _forceDivider = 1000.0f;
    inline static const float _velocityDivider = 10.0f;

    GameWorld* _gameWorld;

public:
    DebugRenderer();
    void setGameWorld(GameWorld& gameWorld);
    void renderDebugInfo(Camera& camera, IGameObjectVisibility& objectVisibility);

private:
    void renderVehicleWheels(Vehicle& vehicle);
    void renderVehicleBody(Vehicle& vehicle);
    void renderVehicleChassis(Vehicle& vehicle);
    void renderVehicleAxis(Vehicle& vehicle);
    void renderGround(Collection<WorldPrimitive*>& ground);
    void renderBarriers(Collection<WorldPrimitive*>& barriers);
    void renderOuterCorners(Collection<Line*>& outerCorders);
    void renderGrid();
    void renderGlobalAxis();
};
