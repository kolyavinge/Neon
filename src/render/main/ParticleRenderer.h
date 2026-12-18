#pragma once

#include <lib/di/Resolver.h>
#include <lib/system.h>
#include <model/world/GameObjectVisibility.h>
#include <model/world/WorldSegment.h>
#include <render/lib/VAORenderer.h>
#include <render/shaderprograms/ParticleShaderProgram.h>

class ParticleRenderer : public Object {

    VAORenderer& _vaoRenderer;

public:
    static ParticleRenderer* resolve(Resolver& resolver) {
        return new ParticleRenderer(
            resolver.resolve<VAORenderer>());
    }

    ParticleRenderer(
        VAORenderer& vaoRenderer);

    void render(ParticleShaderProgram& shader, IGameObjectVisibility& objectVisibility);

private:
    void renderSegmentParticles(ParticleShaderProgram& shader, IGameObjectVisibility& objectVisibility, WorldSegment& worldSegment, VisibilityState state);
    void renderParticles(ParticleShaderProgram& shader, IGameObjectVisibility& objectVisibility, WorldSegment& worldSegment, bool withDetails);
};
