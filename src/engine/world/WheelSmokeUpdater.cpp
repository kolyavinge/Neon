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
            int particlesCount = (int)(wheel.getSmokeRate() * Constants::wheelSmokeRateParticlesCount);
            if (particlesCount > 0) {
                bool existSpaceForNextParticles = generateNewParticlesForWheel(wheel, particlesCount, segmentCollection);
                if (!existSpaceForNextParticles) return;
            }
        }
    }
}

bool WheelSmokeUpdater::generateNewParticlesForWheel(Wheel& wheel, int particlesCount, WorldSegmentCollection& segmentCollection) {
    WorldSegment& segment = segmentCollection.getWorldSegmentForPoint(wheel.getGroundContactPoint());
    Particles& particles = segment.getWheelSmokeParticles();
    WheelState& prevState = wheel.getPrevState();
    Vector3 travelledDirection = prevState.groundContactPoint.getDirectionTo(wheel.getGroundContactPoint());
    int generatedParticlesCount = 0;
    while (generatedParticlesCount < particlesCount) {
        int particleIndex = particles.findFreeParticleIndex();
        if (particleIndex == -1) return false; // в буфере больше нет места
        Vector3 center = wheel.getGroundContactPoint();
        center.addMultiplied(wheel.getGroundPrimitive()->getFrontNormal(), 0.1f);
        Vector3 position = center;
        // заполняем частицами весь путь, который прошло колесо с последнего кадра
        position.subMultiplied(travelledDirection, _rand.getFloat(0.0f, 1.0f));
        position.addMultiplied(wheel.getGroundPrimitive()->getFrontNormal(), _rand.getFloat(-0.05f, 0.05f));
        position = Math::rotatePoint(position, _rand.getFloat(-Math::piDouble, Math::piDouble), wheel.getFrontNormal(), center);
        Vector3 velocity = travelledDirection;
        velocity.mul(-1.0f);
        if (velocity.isZero()) { // travelledDirection может быть нулевой вектор
            velocity = wheel.getFrontNormal();
            velocity.mul(-Numeric::getSign(wheel.getAngularVelocity()));
        }
        velocity.addMultiplied(wheel.getOutsideNormal(), _rand.getFloat(-0.05f, 0.05f));
        velocity.setLength(_rand.getFloat(0.1f, 0.3f));
        particles.setParticleLifetime(particleIndex, _rand.getFloat(0.5f, 1.0f));
        particles.setParticlePosition(particleIndex, position);
        particles.setParticleVelocity(particleIndex, velocity);
        particles.setParticleSize(particleIndex, _rand.getFloat(0.02f, 0.03f));
        setParticleAdditionalData(particles, particleIndex);
        particles.addOneActiveParticle();
        generatedParticlesCount++;
    }

    return true;
}

void WheelSmokeUpdater::setParticleAdditionalData(Particles& particles, int particleIndex) {
    ParticleAdditionalData& data = particles.getParticleAdditionalData(particleIndex);
    data.sizeTo = _rand.getFloat(0.05f, 0.1f);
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
            velocity.addMultiplied(Constants::upAxis, _rand.getFloat(0.1f, 0.5f) * dt);
            particles.setParticleVelocity(particleIndex, velocity);
            // update size
            float size = particles.getParticleSize(particleIndex);
            size = Math::smoothstep2(size, data.sizeTo, lifetimeFactor);
            particles.setParticleSize(particleIndex, size);
        });
    }
}
