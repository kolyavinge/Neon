#pragma once

#include <lib/Random.h>
#include <lib/system.h>
#include <model/vehicle/Vehicle.h>
#include <model/vehicle/Wheel.h>
#include <model/world/WorldSegmentCollection.h>

class WheelSmokeUpdater : public Object {

    Random _rand;

public:
    void update(Collection<Vehicle>& vehicles, WorldSegmentCollection& segmentCollection);

private:
    int generateNewParticles(Wheel& wheel, int particlesCount, WorldSegmentCollection& segmentCollection);
};
