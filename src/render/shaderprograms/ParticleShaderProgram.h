#pragma once

#include <common/Constants.h>
#include <lib/calc/TransformMatrix4.h>
#include <lib/system.h>
#include <model/common/Light.h>
#include <model/common/Particles.h>
#include <render/lib/Material.h>
#include <render/lib/ShaderProgram.h>

class ParticleShaderProgram : public ShaderProgram {

    inline static const int maxLightsCount = 20; // есть в particle.vert

    struct {
        GLint viewMatrix;
        GLint projectionMatrix;
        GLint materialAmbient;
        GLint materialDiffuse;
        GLint globalLightDirectionView;
        GLint globalLightColor;
        GLint lightsPositionView[maxLightsCount];
        GLint lightsDirectionView[maxLightsCount];
        GLint lightsColor[maxLightsCount];
        GLint lightsMaxDistance[maxLightsCount];
        GLint lightsCount;
        GLint isLightEnabled;
        GLuint particlesData;
    } _locations = {};

    TransformMatrix4* _viewMatrix;

public:
    inline static const int maxParticlesCount = 5000;
    static_assert (Constants::maxWheelSmokeParticlesCount <= ParticleShaderProgram::maxParticlesCount);
    inline static const int maxParticlesDataSizeInBytes = maxParticlesCount * Particles::dataElementsCount * sizeof(float);
    inline static const int circleVerticesCount = 24; // кол-во вершин circleVertices в particle.vert

    ParticleShaderProgram();
    void setViewMatrix(TransformMatrix4& viewMatrix);
    void setProjectionMatrix(TransformMatrix4& projectionMatrix);
    void setMaterial(Material& material);
    void setGlobalLight(Light& globalLight);
    void addLights(Collection<Light*>& lights);
    void enableLight(bool enable);
    void setParticlesData(float* range, int itemsCount);

protected:
    void initAfterLink() override;
};
