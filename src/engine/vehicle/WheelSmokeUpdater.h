#pragma once

#include <lib/Random.h>
#include <lib/system.h>
#include <model/vehicle/Vehicle.h>
#include <model/vehicle/Wheel.h>
#include <model/world/Particles.h>

class WheelSmokeUpdater : public Object {

    Random _rand;

public:
    void update(Particles& wheelSmokeParticles, Collection<Vehicle>& vehicles);

private:
    int generateNewParticles(Particles& wheelSmokeParticles, Wheel& wheel, int particlesCount);
};
