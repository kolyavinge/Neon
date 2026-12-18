#pragma once

#include <lib/calc/Vector3.h>
#include <lib/system.h>

class Particles : public Object {

    int _particlesCount;
    // основные данные по каждой частице: [время жизни, позиция x, y, z], [...], [...]
    // время жизни - нормализованное значение [0;1]
    List<float> _particleData;
    List<Vector3> _particleVelocities;
    float _particleLifetimeSec;
    int _activeParticlesCount;
    int _firstActiveParticleIndex;
    int _lastActiveParticleIndex;
    int _nextFreeParticleIndex;

public:
    // кол-во элементов для каждой частицы в _particleData
    inline static const int dataElementsCount = 4;

    Particles();
    void init(int particlesCount, float maxParticleLifetimeSec);
    bool anyActiveParticles();
    int getFreeParticleIndex();
    void addOneActiveParticle();
    float* getActiveParticlesDataRangeFrom();
    int getActiveParticlesRangeLength();
    int getActiveParticlesDataRangeLength();
    void setParticleAsAlive(int particleIndex);
    void setParticlePosition(int particleIndex, Vector3 position);
    void setParticleVelocity(int particleIndex, Vector3 velocity);
    void update(float dt);
};
