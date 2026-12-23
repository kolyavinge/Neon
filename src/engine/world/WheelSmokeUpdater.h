#pragma once

#include <lib/Random.h>
#include <lib/system.h>
#include <model/common/Particles.h>
#include <model/vehicle/Vehicle.h>
#include <model/vehicle/Wheel.h>
#include <model/world/WorldSegmentCollection.h>

class WheelSmokeUpdater : public Object {

    Random _rand;

public:
    void update(Collection<Vehicle>& vehicles, WorldSegmentCollection& segmentCollection, float dt);

private:
    void generateNewParticles(Collection<Vehicle>& vehicles, WorldSegmentCollection& segmentCollection, float dt);
    bool generateNewParticlesForWheel(Wheel& wheel, int particlesCount, WorldSegmentCollection& segmentCollection, float dt);
    void setParticleAdditionalData(Particles& particles, int particleIndex);
    void updateParticleVelocities(WorldSegmentCollection& segmentCollection, float dt);
};
