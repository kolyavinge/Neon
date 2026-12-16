#pragma once

#include <common/constants.h>
#include <lib/calc/Vector3.h>
#include <lib/system.h>
#include <model/common/Camera.h>
#include <model/common/Light.h>
#include <model/vehicle/Vehicle.h>
#include <model/world/WorldSegment.h>
#include <model/world/WorldSegmentCollection.h>

enum class VisibilityState {
    notVisible = -1, // обьект не виден
    shape = 0,       // виден только силуэт
    low = 1,         // с низкой
    medium = 2,      // со средней детализацией
    high = 3,        // обьект виден с максимальной детализацией
    _count = 4
};

class IGameObjectVisibility {

public:
    virtual ~IGameObjectVisibility() = default;
    virtual Collection<WorldSegment*>& getVisibleSegments() = 0;
    virtual VisibilityState getSegmentVisibilityState(int segmentIndex) = 0;
    virtual VisibilityState getVehicleVisibilityState(Vehicle& vehicle) = 0;
    virtual Collection<Light*>& getLightsForSegment(WorldSegment& segment) = 0;
    virtual Collection<Light*>& getLightsForVehicle(Vehicle& vehicle) = 0;
};

class GameObjectVisibility : public Object, public IGameObjectVisibility {

    Camera* _camera;
    WorldSegmentCollection* _segmentCollection;
    Collection<Vehicle>* _vehicles;
    List<Light> _lightsWithoutSpecular;
    List<Light*> _lightsResultTmp;

public:
    Vector3 cameraPosition;
    Vector3 cameraLookDirection;
    List<WorldSegment*> visibleSegments;
    List<VisibilityState> visibleSegmentStates;
    Array<VisibilityState, CommonConstants::maxVehiclesCount> vehicleVisibilityStates;

    GameObjectVisibility();
    void init(WorldSegmentCollection& segmentCollection, Collection<Vehicle>& vehicles, int allSegmentsCount);
    void setCamera(Camera& camera);

    // interface IGameObjectVisibility
    Collection<WorldSegment*>& getVisibleSegments() override;
    VisibilityState getSegmentVisibilityState(int segmentIndex) override;
    VisibilityState getVehicleVisibilityState(Vehicle& vehicle) override;
    Collection<Light*>& getLightsForSegment(WorldSegment& segment) override;
    Collection<Light*>& getLightsForVehicle(Vehicle& vehicle) override;
};
