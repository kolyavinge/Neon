#include <model/common/Particles.h>

ParticleAdditionalData::ParticleAdditionalData() {
    sizeTo = 0.0f;
}

Particles::Particles() {
    _particlesCount = 0;
    _particleLifetimeSec = 0;
    _activeParticlesCount = 0;
    _firstActiveParticleIndex = -1;
    _lastActiveParticleIndex = -1;
    _nextFreeParticleIndex = 0;
}

void Particles::init(int particlesCount, float particleLifetimeSec, Material material) {
    _particlesCount = particlesCount;
    _particleData.prepareEnoughCapacity(_particlesCount * Particles::dataElementsCount);
    _particleVelocities.prepareEnoughCapacity(_particlesCount);
    _particleAdditionalData.prepareEnoughCapacity(_particlesCount);
    _particleData.populateCapacity();
    _particleVelocities.populateCapacity();
    _particleAdditionalData.populateCapacity();
    _particleLifetimeSec = particleLifetimeSec;
    _material = material;
    _activeParticlesCount = 0;
    _nextFreeParticleIndex = 0;
}

int Particles::getTotalCount() {
    return _particlesCount;
}

float Particles::getParticlesLifetimeSec() {
    return _particleLifetimeSec;
}

bool Particles::anyActiveParticles() {
    return _activeParticlesCount > 0;
}

int Particles::findFreeParticleIndex() {
    int result = -1;
    for (int particleIndex = _nextFreeParticleIndex; particleIndex < _particlesCount; particleIndex++) {
        int lifetimeIndex = particleIndex * Particles::dataElementsCount;
        if (_particleData[lifetimeIndex] == 0.0f) {
            result = particleIndex;
            break;
        }
    }
    if (result == -1) {
        for (int particleIndex = 0; particleIndex < _nextFreeParticleIndex; particleIndex++) {
            int lifetimeIndex = particleIndex * Particles::dataElementsCount;
            if (_particleData[lifetimeIndex] == 0.0f) {
                result = particleIndex;
                break;
            }
        }
    }

    if (result != -1) {
        _nextFreeParticleIndex = result + 1;
        if (_nextFreeParticleIndex == _particlesCount) {
            _nextFreeParticleIndex = 0;
        }
    }

    return result;
}

void Particles::addOneActiveParticle() {
    _activeParticlesCount++;
}

float* Particles::getActiveParticlesDataRangeFrom() {
    return &_particleData[_firstActiveParticleIndex * Particles::dataElementsCount];
}

int Particles::getActiveParticlesRangeLength() {
    return _lastActiveParticleIndex - _firstActiveParticleIndex + 1;
}

int Particles::getActiveParticlesDataRangeLength() {
    return getActiveParticlesRangeLength() * Particles::dataElementsCount;
}

bool Particles::isParticleAlive(int particleIndex) {
    int lifetimeIndex = particleIndex * Particles::dataElementsCount;
    return _particleData[lifetimeIndex] > 0.0f;
}

float Particles::getParticleLifetime(int particleIndex) {
    int lifetimeIndex = particleIndex * Particles::dataElementsCount;
    return _particleData[lifetimeIndex];
}

Vector3 Particles::getParticlePosition(int particleIndex) {
    int lifetimeIndex = particleIndex * Particles::dataElementsCount;
    Vector3 position(
        _particleData[lifetimeIndex + 1],
        _particleData[lifetimeIndex + 2],
        _particleData[lifetimeIndex + 3]);

    return position;
}

Vector3 Particles::getParticleVelocity(int particleIndex) {
    return _particleVelocities[particleIndex];
}

float Particles::getParticleSize(int particleIndex) {
    int lifetimeIndex = particleIndex * Particles::dataElementsCount;
    return _particleData[lifetimeIndex + 4];
}

Material& Particles::getMaterial() {
    return _material;
}

ParticleAdditionalData& Particles::getParticleAdditionalData(int particleIndex) {
    return _particleAdditionalData[particleIndex];
}

void Particles::setParticleAsAlive(int particleIndex) {
    setParticleLifetime(particleIndex, 1.0f);
}

void Particles::setParticleLifetime(int particleIndex, float lifetime) {
    int lifetimeIndex = particleIndex * Particles::dataElementsCount;
    _particleData[lifetimeIndex] = lifetime;
}

void Particles::setParticlePosition(int particleIndex, Vector3 position) {
    int lifetimeIndex = particleIndex * Particles::dataElementsCount;
    _particleData[lifetimeIndex + 1] = position.x;
    _particleData[lifetimeIndex + 2] = position.y;
    _particleData[lifetimeIndex + 3] = position.z;
}

void Particles::setParticleVelocity(int particleIndex, Vector3 velocity) {
    _particleVelocities[particleIndex] = velocity;
}

void Particles::setParticleSize(int particleIndex, float size) {
    int lifetimeIndex = particleIndex * Particles::dataElementsCount;
    _particleData[lifetimeIndex + 4] = size;
}

void Particles::mulParticleSizeBy(int particleIndex, float mul) {
    int lifetimeIndex = particleIndex * Particles::dataElementsCount;
    _particleData[lifetimeIndex + 4] *= mul;
}

void Particles::setParticleAdditionalData(int particleIndex, ParticleAdditionalData& data) {
    _particleAdditionalData[particleIndex] = data;
}

void Particles::setMaterial(Material material) {
    _material = material;
}

void Particles::update(float dt) {
    if (_activeParticlesCount == 0) return;

    for (int particleIndex = 0; particleIndex < _particlesCount; particleIndex++) {
        int lifetimeIndex = particleIndex * Particles::dataElementsCount;
        if (_particleData[lifetimeIndex] == 0.0f) continue;
        float lifetimeNormalizedStep = dt / _particleLifetimeSec;
        _particleData[lifetimeIndex] -= lifetimeNormalizedStep;
        if (_particleData[lifetimeIndex] <= 0.0f) {
            _particleData[lifetimeIndex] = 0.0f;
            _activeParticlesCount--; // one particle out of life
            continue;
        }
        int positionIndex = lifetimeIndex + 1;
        _particleData[positionIndex + 0] += _particleVelocities[particleIndex].x * dt;
        _particleData[positionIndex + 1] += _particleVelocities[particleIndex].y * dt;
        _particleData[positionIndex + 2] += _particleVelocities[particleIndex].z * dt;
    }

    _firstActiveParticleIndex = -1;
    for (int particleIndex = 0; particleIndex < _particlesCount; particleIndex++) {
        int lifetimeIndex = particleIndex * Particles::dataElementsCount;
        if (_particleData[lifetimeIndex] > 0.0f) {
            _firstActiveParticleIndex = particleIndex;
            break;
        }
    }

    _lastActiveParticleIndex = -1;
    for (int particleIndex = _particlesCount - 1; particleIndex >= 0; particleIndex--) {
        int lifetimeIndex = particleIndex * Particles::dataElementsCount;
        if (_particleData[lifetimeIndex] > 0.0f) {
            _lastActiveParticleIndex = particleIndex;
            break;
        }
    }
}
