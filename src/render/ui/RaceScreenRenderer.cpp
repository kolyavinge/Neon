#include <render/lib/opengl.h>
#include <render/ui/RaceScreenRenderer.h>

RaceScreenRenderer::RaceScreenRenderer(
    MainSceneRenderer& mainSceneRenderer,
    RenderDebuger& renderDebuger) :
    _mainSceneRenderer(mainSceneRenderer),
    _renderDebuger(renderDebuger) {
    _screen = nullptr;
}

void RaceScreenRenderer::setScreen(RaceScreen& screen) {
    _screen = &screen;
}

void RaceScreenRenderer::render() {
    glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
    GameWorld& gameWorld = _screen->getGameWorld();
    _mainSceneRenderer.render(
        gameWorld.getObjectVisibility(),
        gameWorld.getAllVehicles(),
        gameWorld.getCamera(),
        gameWorld.getGlobalLight());
    // dash board renderer
    // vignette renderer

    //_renderDebuger.print(gameWorld);
}

// split screen render
/*
    glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
    GameWorld& gameWorld = _screen->getGameWorld();
    Camera& camera1 = gameWorld.getCamera(0);
    Camera& camera2 = gameWorld.getCamera(1);
    GameObjectVisibility& objectVisibility1 = gameWorld.getObjectVisibility(camera1);
    GameObjectVisibility& objectVisibility2 = gameWorld.getObjectVisibility(camera2);
    Collection<Vehicle>& allVehicles = gameWorld.getAllVehicles();
    _mainSceneRenderer.render(objectVisibility1, allVehicles, camera1, gameWorld.getGlobalLight());
    _mainSceneRenderer.render(objectVisibility2, allVehicles, camera2, gameWorld.getGlobalLight());
    // dash board renderer for split screen
    // vignette renderer
*/
