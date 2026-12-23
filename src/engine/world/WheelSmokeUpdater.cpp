#include <common/Constants.h>
#include <engine/world/WheelSmokeUpdater.h>
#include <lib/calc/Math.h>
#include <lib/calc/Vector3.h>
#include <model/world/WorldSegment.h>

void WheelSmokeUpdater::update(Collection<Vehicle>& vehicles, WorldSegmentCollection& segmentCollection, float dt) {
    updateParticleVelocities(segmentCollection, dt);
    generateNewParticles(vehicles, segmentCollection, dt);
}

void WheelSmokeUpdater::generateNewParticles(Collection<Vehicle>& vehicles, WorldSegmentCollection& segmentCollection, float dt) {
    for (int i = 0; i < vehicles.getCount(); i++) {
        Vehicle& vehicle = vehicles[i];
        for (int j = 0; j < Constants::wheelsCount; j++) {
            Wheel& wheel = vehicle.getWheel(j);
            float smokeRate = wheel.getSmokeRate();
            if (smokeRate == 0.0f) continue;
            int particlesCount = (int)(smokeRate * Constants::wheelSmokeRateParticlesCount);
            int generatedParticlesCount = generateNewParticlesForWheel(wheel, particlesCount, segmentCollection, dt);
            if (generatedParticlesCount == 0) return; // no free space for new particles
        }
    }
}

int WheelSmokeUpdater::generateNewParticlesForWheel(Wheel& wheel, int particlesCount, WorldSegmentCollection& segmentCollection, float dt) {
    WorldSegment& segment = segmentCollection.getWorldSegmentForPoint(wheel.getGroundContactPoint());
    Particles& particles = segment.getWheelSmokeParticles();
    int generatedParticlesCount = 0;
    while (generatedParticlesCount < particlesCount) {
        int particleIndex = particles.findFreeParticleIndex();
        if (particleIndex == -1) return generatedParticlesCount;
        float wheelDistance = wheel.getCenterVelocity().getLength() * dt;
        wheelDistance = Math::max(wheelDistance, 0.1f);
        Vector3 position = wheel.getGroundContactPoint();
        // заполняем частицами весь путь, который прошло колесо
        position.subMultiplied(wheel.getFrontNormal(), _rand.getFloat(0.0f, wheelDistance));
        position.addMultiplied(wheel.getOutsideNormal(), _rand.getFloat(-wheel.getWidth() / 2.0f, wheel.getWidth() / 2.0f));
        position.addMultiplied(wheel.getGroundPrimitive()->getFrontNormal(), _rand.getFloat(0.0f, 0.05f));
        Vector3 velocity = wheel.getGroundPrimitive()->getFrontNormal();
        velocity.sub(wheel.getFrontNormal());
        velocity.addMultiplied(wheel.getOutsideNormal(), _rand.getFloat(-0.05f, 0.05f));
        velocity.setLength(1.0f);
        particles.setParticleAsAlive(particleIndex);
        particles.setParticlePosition(particleIndex, position);
        particles.setParticleVelocity(particleIndex, velocity);
        particles.setParticleSize(particleIndex, _rand.getFloat(0.02f, 0.03f));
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
    // TODO спрятать логику прохода по частицам в отдельный класс
    Collection<WorldSegment*>& segmentsWithParticles = segmentCollection.getSegmentsWithParticles();
    for (int segmentIndex = 0; segmentIndex < segmentsWithParticles.getCount(); segmentIndex++) {
        Particles& particles = segmentsWithParticles[segmentIndex]->getWheelSmokeParticles();
        particles.forEachActiveParticle([&](int particleIndex) {
            float lifetime = particles.getParticleLifetime(particleIndex);
            float lifetimeFactor = 1.0f - lifetime;
            ParticleAdditionalData& data = particles.getParticleAdditionalData(particleIndex);
            // update velocity
            Vector3 velocity = particles.getParticleVelocity(particleIndex);
            //velocity = Math::rotatePoint(velocity, 10.0f * dt, data.pivotAxis, Constants::axisOrigin);
            velocity = Math::smoothstep2(velocity, Vector3(0.0f, 0.0f, 0.5f), lifetimeFactor);
            particles.setParticleVelocity(particleIndex, velocity);
            // update size
            float size = particles.getParticleSize(particleIndex);
            size = Math::smoothstep2(size, 0.05f, lifetimeFactor);
            particles.setParticleSize(particleIndex, size);
        });
    }
}
