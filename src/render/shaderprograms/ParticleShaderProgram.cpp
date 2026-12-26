#include <common/Constants.h>
#include <lib/calc/Vector3.h>
#include <model/common/Particles.h>
#include <render/lib/UniformArray.h>
#include <render/shaderprograms/ParticleShaderProgram.h>

ParticleShaderProgram::ParticleShaderProgram() {
    _viewMatrix = nullptr;
}

void ParticleShaderProgram::initAfterLink() {
    _locations.viewMatrix = getUniformLocation("viewMatrix");
    _locations.projectionMatrix = getUniformLocation("projectionMatrix");
    _locations.materialAmbient = getUniformLocation("material.ambient");
    _locations.materialDiffuse = getUniformLocation("material.diffuse");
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
    _locations.particlesData = createStorageBuffer(1, maxParticlesDataSizeInBytes);
}

void ParticleShaderProgram::setViewMatrix(TransformMatrix4& viewMatrix) {
    _viewMatrix = &viewMatrix;
    setTransformMatrix4(_locations.viewMatrix, viewMatrix);
}

void ParticleShaderProgram::setProjectionMatrix(TransformMatrix4& projectionMatrix) {
    setTransformMatrix4(_locations.projectionMatrix, projectionMatrix);
}

void ParticleShaderProgram::setGlobalLight(Light& globalLight) {
    Vector3 directionView = _viewMatrix->mulVector(globalLight.getDirection());
    setVector3(_locations.globalLightDirectionView, directionView);
    setVector3(_locations.globalLightColor, globalLight.getColor());
}

void ParticleShaderProgram::setMaterial(Material& material) {
    setFloat32(_locations.materialAmbient, material.getAmbient());
    setFloat32(_locations.materialDiffuse, material.getDiffuse());
}

void ParticleShaderProgram::addLights(Collection<Light*>& lights) {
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

void ParticleShaderProgram::enableLight(bool enable) {
    setBoolean(_locations.isLightEnabled, enable);
}

void ParticleShaderProgram::setParticlesData(float* range, int itemsCount) {
    int dataSizeInBytes = (int)(itemsCount * sizeof(float));
    Assert::isTrue(dataSizeInBytes <= maxParticlesDataSizeInBytes);
    setStorageBuffer(_locations.particlesData, dataSizeInBytes, range);
}
