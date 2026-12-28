#include <render/common/ShaderProgramCollection.h>

ShaderProgramCollection::ShaderProgramCollection(
    ShaderCollection& shaderCollection) :
    _shaderCollection(shaderCollection) {
}

void ShaderProgramCollection::initAllPrograms() {
    List<Shader*> shaders;

    shaders.clear();
    shaders.add(&_shaderCollection.mainSceneVertex);
    shaders.add(&_shaderCollection.mainSceneFragment);
    mainScene.init(shaders);

    shaders.clear();
    shaders.add(&_shaderCollection.simpleVertex);
    shaders.add(&_shaderCollection.mainSceneBackgroundFragment);
    mainSceneBackground.init(shaders);

    shaders.clear();
    shaders.add(&_shaderCollection.particleVertex);
    shaders.add(&_shaderCollection.particleFragment);
    particle.init(shaders);

    shaders.clear();
    shaders.add(&_shaderCollection.skidmarkVertex);
    shaders.add(&_shaderCollection.mainSceneFragment);
    skidmark.init(shaders);
}
