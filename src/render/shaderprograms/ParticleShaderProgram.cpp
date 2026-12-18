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
    _locations.globalLightDirectionView = getUniformLocation("globalLight.directionView");
    _locations.globalLightColor = getUniformLocation("globalLight.color");
    //UniformArray lightsPosition, lightsDirection, lightsColor, lightsMaxDistance, lightsIsSpecularEnabled;
    //lightsPosition.init(maxLightsCount, "lights", "positionView");
    //lightsDirection.init(maxLightsCount, "lights", "directionView");
    //lightsColor.init(maxLightsCount, "lights", "color");
    //lightsMaxDistance.init(maxLightsCount, "lights", "maxDistance");
    //for (int i = 0; i < maxLightsCount; i++) {
    //    _locations.lightsPositionView[i] = getUniformLocation(lightsPosition.getNameFor(i));
    //    _locations.lightsDirectionView[i] = getUniformLocation(lightsDirection.getNameFor(i));
    //    _locations.lightsColor[i] = getUniformLocation(lightsColor.getNameFor(i));
    //    _locations.lightsMaxDistance[i] = getUniformLocation(lightsMaxDistance.getNameFor(i));
    //}
    //_locations.lightsCount = getUniformLocation("lightsCount");
    _locations.isLightEnabled = getUniformLocation("isLightEnabled");
    _locations.particleSize = getUniformLocation("particleSize");
    _locations.particlesData = createStorageBuffer(1, Constants::maxWheelSmokeParticlesCount * sizeof(float) * Particles::dataElementsCount);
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

void ParticleShaderProgram::enableLight(bool enable) {
    setBoolean(_locations.isLightEnabled, enable);
}

void ParticleShaderProgram::setParticleSize(float particleSize) {
    setFloat32(_locations.particleSize, particleSize);
}

void ParticleShaderProgram::setParticlesData(float* range, int itemsCount) {
    setStorageBuffer(_locations.particlesData, (int)(itemsCount * sizeof(float)), range);
}
