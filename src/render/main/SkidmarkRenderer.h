#pragma once

#include <lib/di/Resolver.h>
#include <lib/system.h>
#include <model/world/GameObjectVisibility.h>
#include <render/lib/VAORenderer.h>
#include <render/shaderprograms/SkidmarkShaderProgram.h>

class SkidmarkRenderer : public Object {

    VAORenderer& _vaoRenderer;

public:
    static SkidmarkRenderer* resolve(Resolver& resolver) {
        return new SkidmarkRenderer(
            resolver.resolve<VAORenderer>());
    }

    SkidmarkRenderer(
        VAORenderer& vaoRenderer);

    void render(SkidmarkShaderProgram& shader, IGameObjectVisibility& objectVisibility);

private:
    void renderSegmentSkidmarks(
        SkidmarkShaderProgram& shader, IGameObjectVisibility& objectVisibility, WorldSegment& worldSegment, VisibilityState state);
};
