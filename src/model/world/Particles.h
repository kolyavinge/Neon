#pragma once

#include <lib/calc/Vector3.h>
#include <lib/system.h>

class Particles : public Object {

    List<float> _particleLifetimes;
    List<float> _particlePositions;
    List<float> _particleVelocities;
    float _maxParticleLifetime;
    int _activeParticlesCount;
    int _nextFreeParticleIndex;

public:
    Particles();
    void init(int particlesCount, float maxParticleLifetime);
    int getFreeParticleIndex();
    void addOneActiveParticle();
    void setLifetime(int particleIndex, float lifetime);
    void setPosition(int particleIndex, Vector3 position);
    void setVelocity(int particleIndex, Vector3 velocity);
    void updateParticles(float dt);
};
