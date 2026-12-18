#include <common/Constants.h>
#include <engine/world/WheelSmokeUpdater.h>
#include <lib/calc/Vector3.h>
#include <model/common/Particles.h>
#include <model/world/WorldSegment.h>

void WheelSmokeUpdater::update(Collection<Vehicle>& vehicles, WorldSegmentCollection& segmentCollection) {
    for (int i = 0; i < vehicles.getCount(); i++) {
        Vehicle& vehicle = vehicles[i];
        for (int j = 0; j < Constants::wheelsCount; j++) {
            Wheel& wheel = vehicle.getWheel(j);
            float smokeRate = wheel.getSmokeRate();
            if (smokeRate == 0.0f) continue;
            int particlesCount = (int)(smokeRate * Constants::wheelSmokeRateParticlesCount);
            int generatedParticlesCount = generateNewParticles(wheel, particlesCount, segmentCollection);
            if (generatedParticlesCount == 0) return; // no free space for new particles
        }
    }
}

int WheelSmokeUpdater::generateNewParticles(Wheel& wheel, int particlesCount, WorldSegmentCollection& segmentCollection) {
    WorldSegment& segment = segmentCollection.getWorldSegmentForPoint(wheel.getGroundContactPoint());
    Particles& particles = segment.getWheelSmokeParticles();
    int generatedParticlesCount = 0;
    while (generatedParticlesCount < particlesCount) {
        int particleIndex = particles.getFreeParticleIndex();
        if (particleIndex == -1) return generatedParticlesCount;
        Vector3 position = wheel.getGroundContactPoint();
        position.subMultiplied(wheel.getFrontNormal(), _rand.getFloat(0.0f, 0.1f));
        position.addMultiplied(wheel.getOutsideNormal(), _rand.getFloat(-0.1f, 0.1f));
        position.addMultiplied(wheel.getGroundPrimitive()->getFrontNormal(), _rand.getFloat(0.0f, 0.1f));
        Vector3 velocity = wheel.getGroundPrimitive()->getFrontNormal();
        velocity.sub(wheel.getFrontNormal());
        velocity.addMultiplied(wheel.getOutsideNormal(), _rand.getFloat(-0.05f, 0.05f));
        velocity.setLength(_rand.getFloat(1.0f, 2.0f));
        particles.setParticleAsAlive(particleIndex);
        particles.setParticlePosition(particleIndex, position);
        particles.setParticleVelocity(particleIndex, velocity);
        particles.addOneActiveParticle();
        generatedParticlesCount++;
    }

    return generatedParticlesCount;
}
