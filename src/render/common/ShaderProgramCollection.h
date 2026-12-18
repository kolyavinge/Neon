#pragma once

#include <lib/di/Resolver.h>
#include <lib/system.h>
#include <render/common/ShaderCollection.h>
#include <render/shaderprograms/MainSceneBackgroundShaderProgram.h>
#include <render/shaderprograms/MainSceneShaderProgram.h>
#include <render/shaderprograms/ParticleShaderProgram.h>

class ShaderProgramCollection : public Object {

    ShaderCollection& _shaderCollection;

public:
    MainSceneShaderProgram mainScene;
    MainSceneBackgroundShaderProgram mainSceneBackground;
    ParticleShaderProgram particle;

    static ShaderProgramCollection* resolve(Resolver& resolver) {
        return new ShaderProgramCollection(
            resolver.resolve<ShaderCollection>());
    }

    ShaderProgramCollection(
        ShaderCollection& shaderCollection);

    void initAllPrograms();
};
