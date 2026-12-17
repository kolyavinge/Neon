#pragma once

#include <lib/Random.h>
#include <lib/system.h>
#include <model/common/Particles.h>
#include <model/vehicle/Vehicle.h>
#include <model/vehicle/Wheel.h>

class WheelSmokeUpdater : public Object {

    Random _rand;

public:
    void update(Collection<Vehicle>& vehicles, output Particles& wheelSmokeParticles);

private:
    int generateNewParticles(Wheel& wheel, int particlesCount, output Particles& wheelSmokeParticles);
};
