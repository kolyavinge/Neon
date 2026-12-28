#include <lib/calc/TransformMatrix4.h>
#include <model/vehicle/VehicleLights.h>
#include <render/main/MainSceneRenderer.h>

MainSceneRenderer::MainSceneRenderer(
    WorldSegmentRenderer& worldSegmentRenderer,
    VehicleRenderer& vehicleRenderer,
    SkidmarkRenderer& skidmarkRenderer,
    ParticleRenderer& particleRenderer,
    BackgroundRenderer& backgroundRenderer,
    DebugRenderer& debugRenderer,
    ShaderProgramCollection& shaderProgramCollection,
    RenderDebuger& renderDebuger) :
    _worldSegmentRenderer(worldSegmentRenderer),
    _vehicleRenderer(vehicleRenderer),
    _skidmarkRenderer(skidmarkRenderer),
    _particleRenderer(particleRenderer),
    _backgroundRenderer(backgroundRenderer),
    _debugRenderer(debugRenderer),
    _mainSceneShader(shaderProgramCollection.mainScene),
    _skidmarkShader(shaderProgramCollection.skidmark),
    _particleShader(shaderProgramCollection.particle),
    _renderDebuger(renderDebuger) {
}

void MainSceneRenderer::render(
    IGameObjectVisibility& objectVisibility,
    Collection<Vehicle>& vehicles,
    Camera& camera,
    Light& globalLight) {
    _frameStopwatch.beginFrame();

    // background
    _backgroundRenderer.render();

    // main objects
    _mainSceneShader.use();
    _mainSceneShader.setViewMatrix(camera.getViewMatrix());
    _mainSceneShader.setProjectionMatrix(camera.getProjectionMatrix());
    _mainSceneShader.setGlobalLight(globalLight);
    _worldSegmentRenderer.render(_mainSceneShader, objectVisibility);
    _vehicleRenderer.render(_mainSceneShader, vehicles, objectVisibility);
    _mainSceneShader.unuse();

    // skidmarks
    _skidmarkShader.use();
    _skidmarkShader.setViewMatrix(camera.getViewMatrix());
    _skidmarkShader.setProjectionMatrix(camera.getProjectionMatrix());
    _skidmarkShader.setGlobalLight(globalLight);
    _skidmarkRenderer.render(_skidmarkShader, objectVisibility);
    _skidmarkShader.unuse();

    // particles
    _particleShader.use();
    _particleShader.setViewMatrix(camera.getViewMatrix());
    _particleShader.setProjectionMatrix(camera.getProjectionMatrix());
    _particleShader.setGlobalLight(globalLight);
    _particleRenderer.render(_particleShader, objectVisibility);
    _particleShader.unuse();

    //_debugRenderer.renderDebugInfo(camera, objectVisibility);

    _frameStopwatch.endFrame();
    _renderDebuger.renderTimeMsc = _frameStopwatch.renderTimeMsc;
}
