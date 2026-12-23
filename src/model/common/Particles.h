#pragma once

#include <lib/calc/Vector3.h>
#include <lib/system.h>
#include <render/lib/Material.h>

class ParticleAdditionalData : public Object {

public:
    //Vector3 pivotAxis;
    float sizeTo;

    ParticleAdditionalData();
};

class Particles : public Object {

    int _particlesCount;
    // основные данные по каждой частице: [время жизни, позиция x, y, z, размер], [...], [...]
    // такой способ хранения удобен для последующей предачи в шейдер
    // время жизни - нормализованное значение [0;1]
    float _particleLifetimeSec;
    List<float> _particleData;
    List<Vector3> _particleVelocities;
    List<ParticleAdditionalData> _particleAdditionalData;
    Material _material;
    int _activeParticlesCount;
    int _firstActiveParticleIndex;
    int _lastActiveParticleIndex;
    int _nextFreeParticleIndex;

public:
    // кол-во элементов для каждой частицы в _particleData (есть в particle.vert)
    inline static const int dataElementsCount = 5;

    Particles();
    void init(int particlesCount, float particleLifetimeSec, Material material);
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
    float getParticleSize(int particleIndex);
    Material& getMaterial();
    ParticleAdditionalData& getParticleAdditionalData(int particleIndex);
    void setParticleAsAlive(int particleIndex);
    void setParticleLifetime(int particleIndex, float lifetime);
    void setParticlePosition(int particleIndex, Vector3 position);
    void setParticleVelocity(int particleIndex, Vector3 velocity);
    void setParticleSize(int particleIndex, float size);
    void mulParticleSizeBy(int particleIndex, float mul);
    void setParticleAdditionalData(int particleIndex, ParticleAdditionalData& data);
    void setMaterial(Material material);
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
