#pragma once

#include <lib/system.h>
#include <model/vehicle/Vehicle.h>
#include <model/world/WorldSegmentCollection.h>

class SkidmarkUpdater : public Object {

public:
    void update(Collection<Vehicle>& vehicles, WorldSegmentCollection& segmentCollection);
};
