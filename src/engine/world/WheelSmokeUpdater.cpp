#include <common/Constants.h>
#include <engine/world/WheelSmokeUpdater.h>
#include <lib/calc/Math.h>
#include <lib/calc/Vector3.h>
#include <model/world/WorldSegment.h>

void WheelSmokeUpdater::update(Collection<Vehicle>& vehicles, WorldSegmentCollection& segmentCollection, float dt) {
    updateParticleVelocities(segmentCollection, dt);
    generateNewParticles(vehicles, segmentCollection);
}

void WheelSmokeUpdater::generateNewParticles(Collection<Vehicle>& vehicles, WorldSegmentCollection& segmentCollection) {
    for (int i = 0; i < vehicles.getCount(); i++) {
        Vehicle& vehicle = vehicles[i];
        for (int j = 0; j < Constants::wheelsCount; j++) {
            Wheel& wheel = vehicle.getWheel(j);
            float smokeRate = wheel.getSmokeRate();
            if (smokeRate == 0.0f) continue;
            int particlesCount = (int)(smokeRate * Constants::wheelSmokeRateParticlesCount);
            int generatedParticlesCount = generateNewParticlesForWheel(wheel, particlesCount, segmentCollection);
            if (generatedParticlesCount == 0) return; // no free space for new particles
        }
    }
}

int WheelSmokeUpdater::generateNewParticlesForWheel(Wheel& wheel, int particlesCount, WorldSegmentCollection& segmentCollection) {
    WorldSegment& segment = segmentCollection.getWorldSegmentForPoint(wheel.getGroundContactPoint());
    Particles& particles = segment.getWheelSmokeParticles();
    int generatedParticlesCount = 0;
    while (generatedParticlesCount < particlesCount) {
        int particleIndex = particles.findFreeParticleIndex();
        if (particleIndex == -1) return generatedParticlesCount;
        Vector3 position = wheel.getGroundContactPoint();
        position.subMultiplied(wheel.getFrontNormal(), _rand.getFloat(0.0f, 0.1f));
        position.addMultiplied(wheel.getOutsideNormal(), _rand.getFloat(-0.05f, 0.05f));
        position.addMultiplied(wheel.getGroundPrimitive()->getFrontNormal(), _rand.getFloat(0.0f, 0.05f));
        Vector3 velocity = wheel.getGroundPrimitive()->getFrontNormal();
        velocity.sub(wheel.getFrontNormal());
        velocity.addMultiplied(wheel.getOutsideNormal(), _rand.getFloat(-0.05f, 0.05f));
        velocity.setLength(5.0f + _rand.getFloat(0.0f, 1.0f));
        particles.setParticleAsAlive(particleIndex);
        particles.setParticlePosition(particleIndex, position);
        particles.setParticleVelocity(particleIndex, velocity);
        setParticleAdditionalData(wheel, particles, particleIndex);
        particles.addOneActiveParticle();
        generatedParticlesCount++;
    }

    return generatedParticlesCount;
}

void WheelSmokeUpdater::setParticleAdditionalData(Wheel& wheel, Particles& particles, int particleIndex) {
    ParticleAdditionalData& data = particles.getParticleAdditionalData(particleIndex);
    data.pivotAxis = wheel.getPivotAxis();
    particles.setParticleAdditionalData(particleIndex, data);
}

void WheelSmokeUpdater::updateParticleVelocities(WorldSegmentCollection& segmentCollection, float dt) {
    Collection<WorldSegment*>& segmentsWithParticles = segmentCollection.getSegmentsWithParticles();
    for (int segmentIndex = 0; segmentIndex < segmentsWithParticles.getCount(); segmentIndex++) {
        Particles& particles = segmentsWithParticles[segmentIndex]->getWheelSmokeParticles();
        particles.forEachActiveParticle([&](int particleIndex) {
            ParticleAdditionalData& data = particles.getParticleAdditionalData(particleIndex);
            Vector3 velocity = particles.getParticleVelocity(particleIndex);
            velocity = Math::rotatePoint(velocity, 1.0f * dt, data.pivotAxis, Constants::axisOrigin);
            velocity.mul(0.9f);
            particles.setParticleVelocity(particleIndex, velocity);
        });
    }
}
