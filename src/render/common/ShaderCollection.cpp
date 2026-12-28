#include <common/resource.h>
#include <render/common/ShaderCollection.h>

ShaderCollection::ShaderCollection(
    ResourceManager& resourceManager,
    ShaderCompiler& shaderCompiler) :
    _resourceManager(resourceManager),
    _shaderCompiler(shaderCompiler) {
}

void ShaderCollection::loadAllShaders() {
    loadShader(IDR_SHADER_SIMPLE_VERT, ShaderType::vertex, output simpleVertex);
    loadShader(IDR_SHADER_MAINSCENE_VERT, ShaderType::vertex, output mainSceneVertex);
    loadShader(IDR_SHADER_MAINSCENE_FRAG, ShaderType::fragment, output mainSceneFragment);
    loadShader(IDR_SHADER_MAINSCENEBACKGROUND_FRAG, ShaderType::fragment, output mainSceneBackgroundFragment);
    loadShader(IDR_SHADER_PARTICLE_VERT, ShaderType::vertex, output particleVertex);
    loadShader(IDR_SHADER_PARTICLE_FRAG, ShaderType::fragment, output particleFragment);
    loadShader(IDR_SHADER_SKIDMARK_VERT, ShaderType::vertex, output skidmarkVertex);
}

void ShaderCollection::loadShader(int shaderResourceId, ShaderType shaderType, output Shader& shader) {
    String source = _resourceManager.getTextFileContent(shaderResourceId);
    _shaderCompiler.compile(source, shaderType, output shader);
}
