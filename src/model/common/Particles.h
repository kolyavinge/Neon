#pragma once

#include <lib/calc/Vector3.h>
#include <lib/system.h>

class ParticleAdditionalData : public Object {

public:
    Vector3 pivotAxis;
};

class Particles : public Object {

    int _particlesCount;
    // основные данные по каждой частице: [время жизни, позиция x, y, z], [...], [...]
    // такой способ хранения удобен для последующей предачи в шейдер
    // время жизни - нормализованное значение [0;1]
    List<float> _particleData;
    List<Vector3> _particleVelocities;
    List<ParticleAdditionalData> _particleAdditionalData;
    float _particleLifetimeSec;
    int _activeParticlesCount;
    int _firstActiveParticleIndex;
    int _lastActiveParticleIndex;
    int _nextFreeParticleIndex;

public:
    // кол-во элементов для каждой частицы в _particleData
    inline static const int dataElementsCount = 4;

    Particles();
    void init(int particlesCount, float particleLifetimeSec);
    int getTotalCount();
    float getParticlesLifetimeSec();
    bool anyActiveParticles();
    int findFreeParticleIndex();
    void addOneActiveParticle();
    float* getActiveParticlesDataRangeFrom();
    int getActiveParticlesRangeLength();
    int getActiveParticlesDataRangeLength();
    bool isParticleAlive(int particleIndex);
    float getParticleLifetime(int particleIndex);
    Vector3 getParticlePosition(int particleIndex);
    Vector3 getParticleVelocity(int particleIndex);
    ParticleAdditionalData& getParticleAdditionalData(int particleIndex);
    void setParticleAsAlive(int particleIndex);
    void setParticlePosition(int particleIndex, Vector3 position);
    void setParticleVelocity(int particleIndex, Vector3 velocity);
    void setParticleAdditionalData(int particleIndex, ParticleAdditionalData& data);
    void update(float dt);

    template<class T>
    void forEachActiveParticle(T&& pred) {
        if (!anyActiveParticles()) return;
        for (int particleIndex = _firstActiveParticleIndex; particleIndex <= _lastActiveParticleIndex; particleIndex++) {
            int lifetimeIndex = particleIndex * Particles::dataElementsCount;
            if (_particleData[lifetimeIndex] > 0.0f) {
                pred(particleIndex);
            }
        }
    }
};
