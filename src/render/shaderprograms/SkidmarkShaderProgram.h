#pragma once

#include <lib/calc/TransformMatrix4.h>
#include <lib/system.h>
#include <model/common/Light.h>
#include <model/world/Skidmarks.h>
#include <render/lib/Material.h>
#include <render/lib/ShaderProgram.h>

class SkidmarkShaderProgram : public ShaderProgram {

    inline static const int maxLightsCount = 20; // есть в mainScene.frag
    inline static const int maxSkidmarksDataSizeInBytes = Skidmarks::maxSkidmarksDataLength * sizeof(float);

    struct {
        GLint viewMatrix;
        GLint projectionMatrix;
        GLint useTexture;
        GLint materialAmbient;
        GLint materialDiffuse;
        GLint materialSpecular;
        GLint materialShininess;
        GLint globalLightDirectionView;
        GLint globalLightColor;
        GLint lightsPositionView[maxLightsCount];
        GLint lightsDirectionView[maxLightsCount];
        GLint lightsColor[maxLightsCount];
        GLint lightsMaxDistance[maxLightsCount];
        GLint lightsCount;
        GLint isLightEnabled;
        GLuint skidmarksData;
    } _locations = {};

    TransformMatrix4* _viewMatrix;

public:
    inline static const int verticesCount = 6;

    SkidmarkShaderProgram();
    void setViewMatrix(TransformMatrix4& viewMatrix);
    void setProjectionMatrix(TransformMatrix4& projectionMatrix);
    void useTexture(bool useTexture);
    void setMaterial(Material& material);
    void setGlobalLight(Light& globalLight);
    void addLights(Collection<Light*>& lights);
    void enableLight(bool enable);
    void setSkidmarksData(float* skidmarksData, int skidmarksDataLength);

protected:
    void initAfterLink() override;
};
