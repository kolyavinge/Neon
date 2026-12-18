#pragma once

#include <lib/calc/TransformMatrix4.h>
#include <lib/system.h>
#include <model/common/Light.h>
#include <render/lib/ShaderProgram.h>

class ParticleShaderProgram : public ShaderProgram {

    struct {
        GLint viewMatrix;
        GLint projectionMatrix;
        GLint globalLightDirectionView;
        GLint globalLightColor;
        //GLint lightsPositionView[maxLightsCount];
        //GLint lightsDirectionView[maxLightsCount];
        //GLint lightsColor[maxLightsCount];
        //GLint lightsMaxDistance[maxLightsCount];
        //GLint lightsCount;
        GLint isLightEnabled;
        GLuint lifetimes;
        GLuint positions;
    } _locations = {};

    TransformMatrix4* _viewMatrix;

public:
    ParticleShaderProgram();
    void setViewMatrix(TransformMatrix4& viewMatrix);
    void setProjectionMatrix(TransformMatrix4& projectionMatrix);
    void setGlobalLight(Light& globalLight);
    void enableLight(bool enable);
    void setParticleLifetimes(float* range, int itemsCount);
    void setParticlePositions(float* range, int itemsCount);

protected:
    void initAfterLink() override;
};
