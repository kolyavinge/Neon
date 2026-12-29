#include <render/lib/UniformArray.h>
#include <render/shaderprograms/SkidmarkShaderProgram.h>

SkidmarkShaderProgram::SkidmarkShaderProgram() {
    _viewMatrix = nullptr;
}

void SkidmarkShaderProgram::initAfterLink() {
    _locations.viewMatrix = getUniformLocation("viewMatrix");
    _locations.projectionMatrix = getUniformLocation("projectionMatrix");
    _locations.useTexture = getUniformLocation("useTexture");
    _locations.materialAmbient = getUniformLocation("material.ambient");
    _locations.materialDiffuse = getUniformLocation("material.diffuse");
    _locations.materialSpecular = getUniformLocation("material.specular");
    _locations.materialShininess = getUniformLocation("material.shininess");
    _locations.globalLightDirectionView = getUniformLocation("globalLight.directionView");
    _locations.globalLightColor = getUniformLocation("globalLight.color");
    UniformArray lightsPosition, lightsDirection, lightsColor, lightsMaxDistance;
    lightsPosition.init(maxLightsCount, "lights", "positionView");
    lightsDirection.init(maxLightsCount, "lights", "directionView");
    lightsColor.init(maxLightsCount, "lights", "color");
    lightsMaxDistance.init(maxLightsCount, "lights", "maxDistance");
    for (int i = 0; i < maxLightsCount; i++) {
        _locations.lightsPositionView[i] = getUniformLocation(lightsPosition.getNameFor(i));
        _locations.lightsDirectionView[i] = getUniformLocation(lightsDirection.getNameFor(i));
        _locations.lightsColor[i] = getUniformLocation(lightsColor.getNameFor(i));
        _locations.lightsMaxDistance[i] = getUniformLocation(lightsMaxDistance.getNameFor(i));
    }
    _locations.lightsCount = getUniformLocation("lightsCount");
    _locations.isLightEnabled = getUniformLocation("isLightEnabled");
    _locations.skidmarksData = createStorageBuffer(2, maxSkidmarksDataSizeInBytes);
}

void SkidmarkShaderProgram::setViewMatrix(TransformMatrix4& viewMatrix) {
    _viewMatrix = &viewMatrix;
    setTransformMatrix4(_locations.viewMatrix, viewMatrix);
}

void SkidmarkShaderProgram::setProjectionMatrix(TransformMatrix4& projectionMatrix) {
    setTransformMatrix4(_locations.projectionMatrix, projectionMatrix);
}

void SkidmarkShaderProgram::useTexture(bool useTexture) {
    setBoolean(_locations.useTexture, useTexture);
}

void SkidmarkShaderProgram::setMaterial(Material& material) {
    setFloat32(_locations.materialAmbient, material.getAmbient());
    setFloat32(_locations.materialDiffuse, material.getDiffuse());
    setFloat32(_locations.materialSpecular, material.getSpecular());
    setFloat32(_locations.materialShininess, material.getShininess());
}

void SkidmarkShaderProgram::setGlobalLight(Light& globalLight) {
    Vector3 directionView = _viewMatrix->mulVector(globalLight.getDirection());
    setVector3(_locations.globalLightDirectionView, directionView);
    setVector3(_locations.globalLightColor, globalLight.getColor());
}

void SkidmarkShaderProgram::addLights(Collection<Light*>& lights) {
    Assert::isTrue(lights.getCount() < maxLightsCount);
    for (int i = 0; i < lights.getCount(); i++) {
        Light& light = *lights[i];
        Vector3 lightPositionView = _viewMatrix->mulPoint(light.getPosition());
        Vector3 lightDirectionView = _viewMatrix->mulVector(light.getDirection());
        setVector3(_locations.lightsPositionView[i], lightPositionView);
        setVector3(_locations.lightsDirectionView[i], lightDirectionView);
        setVector3(_locations.lightsColor[i], light.getColor());
        setFloat32(_locations.lightsMaxDistance[i], light.getMaxDistance());
    }
    setInt32(_locations.lightsCount, lights.getCount());
}

void SkidmarkShaderProgram::enableLight(bool enable) {
    setBoolean(_locations.isLightEnabled, enable);
}

void SkidmarkShaderProgram::setSkidmarksData(float* skidmarksData, int skidmarksDataLength) {
    int dataSizeInBytes = (int)(skidmarksDataLength * sizeof(float));
    Assert::isTrue(dataSizeInBytes <= maxSkidmarksDataSizeInBytes);
    setStorageBuffer(_locations.skidmarksData, dataSizeInBytes, skidmarksData);
}
