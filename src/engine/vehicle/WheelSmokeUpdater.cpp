#include <common/Constants.h>
#include <engine/vehicle/WheelSmokeUpdater.h>
#include <lib/calc/Vector3.h>

void WheelSmokeUpdater::update(Collection<Vehicle>& vehicles, output Particles& wheelSmokeParticles) {
    for (int i = 0; i < vehicles.getCount(); i++) {
        Vehicle& vehicle = vehicles[i];
        for (int j = 0; j < Constants::wheelsCount; j++) {
            Wheel& wheel = vehicle.getWheel(j);
            float smokeRate = wheel.getSmokeRate();
            if (smokeRate == 0.0f) continue;
            int particlesCount = (int)(smokeRate * Constants::wheelSmokeRateParticlesCount);
            int generatedParticlesCount = generateNewParticles(wheel, particlesCount, output wheelSmokeParticles);
            if (generatedParticlesCount == 0) return; // no free space for new particles
        }
    }
}

int WheelSmokeUpdater::generateNewParticles(Wheel& wheel, int particlesCount, output Particles& wheelSmokeParticles) {
    int generatedParticlesCount = 0;
    while (generatedParticlesCount < particlesCount) {
        int particleIndex = wheelSmokeParticles.getFreeParticleIndex();
        if (particleIndex == -1) return generatedParticlesCount;
        Vector3 position = wheel.getGroundContactPoint();
        position.subMultiplied(wheel.getFrontNormal(), _rand.getFloat(0.0f, 0.1f));
        position.addMultiplied(wheel.getOutsideNormal(), _rand.getFloat(-0.3f, 0.3f));
        position.addMultiplied(wheel.getGroundPrimitive()->getFrontNormal(), _rand.getFloat(0.0f, 0.1f));
        Vector3 velocity = wheel.getGroundPrimitive()->getFrontNormal();
        velocity.sub(wheel.getFrontNormal());
        velocity.addMultiplied(wheel.getOutsideNormal(), _rand.getFloat(-0.05f, 0.05f));
        velocity.setLength(0.1f);
        wheelSmokeParticles.setLifetime(particleIndex, 1.0f);
        wheelSmokeParticles.setPosition(particleIndex, position);
        wheelSmokeParticles.setVelocity(particleIndex, velocity);
        wheelSmokeParticles.addOneActiveParticle();
        generatedParticlesCount++;
    }

    return generatedParticlesCount;
}
