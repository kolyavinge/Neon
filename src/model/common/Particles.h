#pragma once

#include <lib/calc/Vector3.h>
#include <lib/system.h>

class Particles : public Object {

    List<float> _particleLifetimes;
    List<float> _particlePositions;
    List<float> _particleVelocities;
    float _maxParticleLifetime;
    int _activeParticlesCount;
    int _firstActiveParticleIndex;
    int _lastActiveParticleIndex;
    int _nextFreeParticleIndex;

public:
    Particles();
    void init(int particlesCount, float maxParticleLifetime);
    bool anyActiveParticles();
    int getFreeParticleIndex();
    void addOneActiveParticle();
    float* getActiveLifetimesRangeFrom();
    float* getActivePositionsRangeFrom();
    int getActiveParticlesRangeLength();
    void setParticleLifetime(int particleIndex, float lifetime);
    void setParticlePosition(int particleIndex, Vector3 position);
    void setParticleVelocity(int particleIndex, Vector3 velocity);
    void update(float dt);
};
