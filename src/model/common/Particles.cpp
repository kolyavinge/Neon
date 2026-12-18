#include <model/common/Particles.h>

Particles::Particles() {
    _maxParticleLifetime = 0;
    _activeParticlesCount = 0;
    _firstActiveParticleIndex = -1;
    _lastActiveParticleIndex = -1;
    _nextFreeParticleIndex = 0;
}

void Particles::init(int particlesCount, float maxParticleLifetime) {
    _particleLifetimes.prepareEnoughCapacity(particlesCount);
    _particlePositions.prepareEnoughCapacity(3 * particlesCount);
    _particleVelocities.prepareEnoughCapacity(3 * particlesCount);
    _particleLifetimes.populateCapacityByZero();
    _particlePositions.populateCapacityByZero();
    _particleVelocities.populateCapacityByZero();
    _maxParticleLifetime = maxParticleLifetime;
    _activeParticlesCount = 0;
    _nextFreeParticleIndex = 0;
}

bool Particles::anyActiveParticles() {
    return _activeParticlesCount > 0;
}

int Particles::getFreeParticleIndex() {
    int result = -1;
    for (int particleIndex = _nextFreeParticleIndex; particleIndex < _particleLifetimes.getCount(); particleIndex++) {
        if (_particleLifetimes[particleIndex] == 0.0f) {
            result = particleIndex;
            break;
        }
    }
    if (result == -1) {
        for (int particleIndex = 0; particleIndex < _nextFreeParticleIndex; particleIndex++) {
            if (_particleLifetimes[particleIndex] == 0.0f) {
                result = particleIndex;
                break;
            }
        }
    }

    if (result != -1) {
        _nextFreeParticleIndex = result + 1;
        if (_nextFreeParticleIndex == _particleLifetimes.getCount()) {
            _nextFreeParticleIndex = 0;
        }
    }

    return result;
}

void Particles::addOneActiveParticle() {
    _activeParticlesCount++;
}

float* Particles::getActiveLifetimesRangeFrom() {
    return &_particleLifetimes[_firstActiveParticleIndex];
}

float* Particles::getActivePositionsRangeFrom() {
    return &_particlePositions[3 * _firstActiveParticleIndex];
}

int Particles::getActiveParticlesRangeLength() {
    return _lastActiveParticleIndex - _firstActiveParticleIndex + 1;
}

void Particles::setParticleLifetime(int particleIndex, float lifetime) {
    _particleLifetimes[particleIndex] = lifetime;
}

void Particles::setParticlePosition(int particleIndex, Vector3 position) {
    int positionIndex = 3 * particleIndex;
    _particlePositions[positionIndex + 0] = position.x;
    _particlePositions[positionIndex + 1] = position.y;
    _particlePositions[positionIndex + 2] = position.z;
}

void Particles::setParticleVelocity(int particleIndex, Vector3 velocity) {
    int velocityIndex = 3 * particleIndex;
    _particleVelocities[velocityIndex + 0] = velocity.x;
    _particleVelocities[velocityIndex + 1] = velocity.y;
    _particleVelocities[velocityIndex + 2] = velocity.z;
}

void Particles::update(float dt) {
    if (_activeParticlesCount == 0) return;

    for (int particleIndex = 0; particleIndex < _particleLifetimes.getCount(); particleIndex++) {
        if (_particleLifetimes[particleIndex] == 0.0f) continue;
        _particleLifetimes[particleIndex] -= dt / _maxParticleLifetime;
        if (_particleLifetimes[particleIndex] <= 0.0f) {
            _particleLifetimes[particleIndex] = 0.0f;
            _activeParticlesCount--; // a particle out of life
            continue;
        }
        int positionIndex = 3 * particleIndex;
        _particlePositions[positionIndex + 0] += _particleVelocities[positionIndex + 0]; // x
        _particlePositions[positionIndex + 1] += _particleVelocities[positionIndex + 1]; // y
        _particlePositions[positionIndex + 2] += _particleVelocities[positionIndex + 2]; // z
    }

    _firstActiveParticleIndex = -1;
    for (int particleIndex = 0; particleIndex < _particleLifetimes.getCount(); particleIndex++) {
        if (_particleLifetimes[particleIndex] > 0.0f) {
            _firstActiveParticleIndex = particleIndex;
            break;
        }
    }

    _lastActiveParticleIndex = -1;
    for (int particleIndex = _particleLifetimes.getCount() - 1; particleIndex >= 0; particleIndex--) {
        if (_particleLifetimes[particleIndex] > 0.0f) {
            _lastActiveParticleIndex = particleIndex;
            break;
        }
    }
}
