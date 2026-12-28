#include <common/AssetsDirectory.h>
#include <common/EventManager.h>
#include <common/InputManager.h>
#include <core/Game.h>
#include <core/GameInitializer.h>
#include <core/MainInjectModule.h>
#include <core/PlayerInputManager.h>
#include <core/ScreenManager.h>
#include <debug/DebugRenderer.h>
#include <debug/RenderDebuger.h>
#include <debug/VehicleDebuger.h>
#include <engine/common/CameraSwitcher.h>
#include <engine/vehicle/EngineLogic.h>
#include <engine/vehicle/ForceLogic.h>
#include <engine/vehicle/GearboxLogic.h>
#include <engine/vehicle/SteeringLogic.h>
#include <engine/vehicle/VehicleUpdater.h>
#include <engine/vehicle/WheelLogic.h>
#include <engine/world/BarrierCollisionLogic.h>
#include <engine/world/GameObjectVisibilityUpdater.h>
#include <engine/world/GameWorldInitializer.h>
#include <engine/world/GameWorldUpdater.h>
#include <engine/world/SkidmarkUpdater.h>
#include <engine/world/TrackCollection.h>
#include <engine/world/VehiclesCollisionLogic.h>
#include <engine/world/VisibilityStateLogic.h>
#include <engine/world/WheelGroundContactLogic.h>
#include <engine/world/WheelSmokeUpdater.h>
#include <engine/world/WorldSegmentTreeBuilder.h>
#include <lib/Environment.h>
#include <lib/FileSystem.h>
#include <lib/ResourceManager.h>
#include <render/common/Model3dConverter.h>
#include <render/common/RenderModel3dCollection.h>
#include <render/common/ShaderCollection.h>
#include <render/common/ShaderProgramCollection.h>
#include <render/common/TextureCollection.h>
#include <render/lib/Model3dLoader.h>
#include <render/lib/Model3dVAOBuilder.h>
#include <render/lib/RenderModel3dLoader.h>
#include <render/lib/ShaderCompiler.h>
#include <render/lib/TextureLoader.h>
#include <render/lib/VAORenderer.h>
#include <render/main/BackgroundRenderer.h>
#include <render/main/MainSceneRenderer.h>
#include <render/main/ParticleRenderer.h>
#include <render/main/SkidmarkRenderer.h>
#include <render/main/VehicleRenderer.h>
#include <render/main/WorldSegmentRenderer.h>
#include <render/ui/RaceScreenRenderer.h>
#include <ui/RaceScreen.h>

void MainInjectModule::init(Binder& binder) {
    binder.bindSingleton<AssetsDirectory>(AssetsDirectory::resolve);
    binder.bindSingleton<EventManager>();
    binder.bindSingleton<InputManager>();
    binder.bindSingleton<Game>(Game::resolve);
    binder.bindSingleton<GameInitializer>(GameInitializer::resolve);
    binder.bindSingleton<PlayerInputManager>(PlayerInputManager::resolve);
    binder.bindSingleton<ScreenManager>(ScreenManager::resolve);
    binder.bindSingleton<DebugRenderer>();
    binder.bindSingleton<RenderDebuger>(RenderDebuger::resolve);
    binder.bindSingleton<VehicleDebuger>();
    binder.bindSingleton<CameraSwitcher>();
    binder.bindSingleton<EngineLogic>(EngineLogic::resolve);
    binder.bindSingleton<ForceLogic>(ForceLogic::resolve);
    binder.bindSingleton<GearboxLogic>();
    binder.bindSingleton<SteeringLogic>(SteeringLogic::resolve);
    binder.bindSingleton<VehicleUpdater>(VehicleUpdater::resolve);
    binder.bindSingleton<WheelLogic>();
    binder.bindSingleton<BarrierCollisionLogic>();
    binder.bindSingleton<GameObjectVisibilityUpdater>(GameObjectVisibilityUpdater::resolve);
    binder.bindSingleton<GameWorldInitializer>(GameWorldInitializer::resolve);
    binder.bindSingleton<GameWorldUpdater>(GameWorldUpdater::resolve);
    binder.bindSingleton<SkidmarkUpdater>();
    binder.bindSingleton<TrackCollection>();
    binder.bindSingleton<VehiclesCollisionLogic>();
    binder.bindSingleton<VisibilityStateLogic>();
    binder.bindSingleton<WheelGroundContactLogic>();
    binder.bindSingleton<WheelSmokeUpdater>();
    binder.bindSingleton<WorldSegmentTreeBuilder>();
    binder.bindSingleton<Environment>();
    binder.bindSingleton<FileSystem>();
    binder.bindSingleton<ResourceManager>();
    binder.bindSingleton<Model3dConverter>(Model3dConverter::resolve);
    binder.bindSingleton<RenderModel3dCollection>(RenderModel3dCollection::resolve);
    binder.bindSingleton<ShaderCollection>(ShaderCollection::resolve);
    binder.bindSingleton<ShaderProgramCollection>(ShaderProgramCollection::resolve);
    binder.bindSingleton<TextureCollection>(TextureCollection::resolve);
    binder.bindSingleton<Model3dLoader>(Model3dLoader::resolve);
    binder.bindSingleton<Model3dVAOBuilder>();
    binder.bindSingleton<RenderModel3dLoader>(RenderModel3dLoader::resolve);
    binder.bindSingleton<ShaderCompiler>();
    binder.bindSingleton<TextureLoader>(TextureLoader::resolve);
    binder.bindSingleton<VAORenderer>();
    binder.bindSingleton<BackgroundRenderer>(BackgroundRenderer::resolve);
    binder.bindSingleton<MainSceneRenderer>(MainSceneRenderer::resolve);
    binder.bindSingleton<ParticleRenderer>(ParticleRenderer::resolve);
    binder.bindSingleton<SkidmarkRenderer>(SkidmarkRenderer::resolve);
    binder.bindSingleton<VehicleRenderer>(VehicleRenderer::resolve);
    binder.bindSingleton<WorldSegmentRenderer>(WorldSegmentRenderer::resolve);
    binder.bindSingleton<RaceScreenRenderer>(RaceScreenRenderer::resolve);
    binder.bindSingleton<RaceScreen>(RaceScreen::resolve);
}
