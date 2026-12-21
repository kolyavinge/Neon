#include <render/main/BackgroundRenderer.h>

BackgroundRenderer::BackgroundRenderer(
    ShaderProgramCollection& shaderProgramCollection,
    VAORenderer& vaoRenderer,
    EventManager& eventManager) :
    _shader(shaderProgramCollection.mainSceneBackground),
    _vaoRenderer(vaoRenderer) {
    _backgroundColor = Vector3(43, 37, 46).getNormalized();
    eventManager.attachToEvent(Events::onResizeScreen, [&](EventArgs& args) {
        ResizeScreenEventArgs& rsArgs = (ResizeScreenEventArgs&)args;
        _shader.use();
        _shader.setResolution(rsArgs.width, rsArgs.height);
        _shader.unuse();
    });
}

void BackgroundRenderer::render() {
    glDepthMask(GL_FALSE);
    _shader.use();
    _shader.setBackgroundColor(_backgroundColor);
    _vaoRenderer.renderScreenQuad();
    _shader.unuse();
    glDepthMask(GL_TRUE);
}
