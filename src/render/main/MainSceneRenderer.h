#pragma once

#include <debug/DebugRenderer.h>
#include <debug/RenderDebuger.h>
#include <lib/di/Resolver.h>
#include <lib/system.h>
#include <model/common/Camera.h>
#include <model/common/Light.h>
#include <model/vehicle/Vehicle.h>
#include <model/world/GameObjectVisibility.h>
#include <render/common/ShaderProgramCollection.h>
#include <render/lib/FrameStopwatch.h>
#include <render/main/BackgroundRenderer.h>
#include <render/main/ParticleRenderer.h>
#include <render/main/SkidmarkRenderer.h>
#include <render/main/VehicleRenderer.h>
#include <render/main/WorldSegmentRenderer.h>
#include <render/shaderprograms/MainSceneShaderProgram.h>
#include <render/shaderprograms/ParticleShaderProgram.h>
#include <render/shaderprograms/SkidmarkShaderProgram.h>

class MainSceneRenderer : public Object {

    WorldSegmentRenderer& _worldSegmentRenderer;
    VehicleRenderer& _vehicleRenderer;
    SkidmarkRenderer& _skidmarkRenderer;
    ParticleRenderer& _particleRenderer;
    BackgroundRenderer& _backgroundRenderer;
    DebugRenderer& _debugRenderer;
    MainSceneShaderProgram& _mainSceneShader;
    SkidmarkShaderProgram& _skidmarkShader;
    ParticleShaderProgram& _particleShader;
    RenderDebuger& _renderDebuger;
    FrameStopwatch _frameStopwatch;

public:
    static MainSceneRenderer* resolve(Resolver& resolver) {
        return new MainSceneRenderer(
            resolver.resolve<WorldSegmentRenderer>(),
            resolver.resolve<VehicleRenderer>(),
            resolver.resolve<SkidmarkRenderer>(),
            resolver.resolve<ParticleRenderer>(),
            resolver.resolve<BackgroundRenderer>(),
            resolver.resolve<DebugRenderer>(),
            resolver.resolve<ShaderProgramCollection>(),
            resolver.resolve<RenderDebuger>());
    }

    MainSceneRenderer(
        WorldSegmentRenderer& worldSegmentRenderer,
        VehicleRenderer& vehicleRenderer,
        SkidmarkRenderer& skidmarkRenderer,
        ParticleRenderer& particleRenderer,
        BackgroundRenderer& backgroundRenderer,
        DebugRenderer& debugRenderer,
        ShaderProgramCollection& shaderProgramCollection,
        RenderDebuger& renderDebuger);

    void render(
        IGameObjectVisibility& objectVisibility,
        Collection<Vehicle>& vehicles,
        Camera& camera,
        Light& globalLight);
};
