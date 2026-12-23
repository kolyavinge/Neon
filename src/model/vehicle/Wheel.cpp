#include <common/Constants.h>
#include <lib/SmoothValue.h>
#include <lib/calc/Math.h>
#include <model/vehicle/Wheel.h>

SlipRatio::SlipRatio() {
    drivenVelocity = 0.0f;
    linearVelocity = 0.0f;
    value = 0.0f;
}

SlipRatio::SlipRatio(float driven, float linear, float slipRatio) {
    drivenVelocity = driven;
    linearVelocity = linear;
    value = slipRatio;
}

Wheel::Wheel() {
    _position = (WheelPosition)-1; // unset position
    _radius = 0.0f;
    _width = 0.0f;
    _brakeBias = 0.0f;
    _rotateAngle = 0.0f;
    _steeringAngle = 0.0f;
    _angularVelocity = 0.0f;
    _longitudinalForceBeforeNormalize = 0.0f;
    _lateralForceBeforeNormalize = 0.0f;
    _smokeRate = 0.0f;
    _accumulatedDeflection = 0.0f;
    _slipAngle = 0.0f;
    _hasGroundContact = false;
    _gotGroundContactThisFrame = false;
    _groundPrimitive = nullptr;
}

void Wheel::init(WheelPosition position) {
    _position = position;
    bool isFrontWheel = _position == WheelPosition::frontLeft || _position == WheelPosition::frontRight;
    if (isFrontWheel) {
        _radius = _data.frontWheelRadius;
        _width = _data.frontWheelWidth;
        _brakeBias = _data.frontBrakeBias;
    } else {
        _radius = _data.rearWheelRadius;
        _width = _data.rearWheelWidth;
        _brakeBias = _data.rearBrakeBias;
    }
    _rotateAngle = 0.0f;
    _steeringAngle = 0.0f;
    _angularVelocity = 0.0f;
    _longitudinalForceBeforeNormalize = 0.0f;
    _lateralForceBeforeNormalize = 0.0f;
    _smokeRate = 0.0f;
    _accumulatedDeflection = 0.0f;
    _slipAngle = 0.0f;
    _hasGroundContact = false;
    _gotGroundContactThisFrame = false;
    _groundContactPoint.setZero();
    _groundPrimitive = nullptr;
    _frontNormal = Constants::frontAxis;
    if (position == WheelPosition::frontLeft || position == WheelPosition::rearLeft) {
        _outsideNormal = Constants::leftAxis;
    } else {
        _outsideNormal = Constants::rightAxis;
    }
    _center.setZero();
    _centerVelocity.setZero();
    _longitudinalForce.setZero();
    _lateralForce.setZero();
}

WheelPosition Wheel::getPosition() {
    return _position;
}

bool Wheel::isDrive() {
    return _position == WheelPosition::rearLeft || _position == WheelPosition::rearRight;
}

float Wheel::getRadius() {
    return _radius;
}

float Wheel::getWidth() {
    return _width;
}

float Wheel::getBrakeBias() {
    return _brakeBias;
}

float Wheel::getRotateAngle() {
    return _rotateAngle;
}

Vector3 Wheel::getPivotAxis() {
    Vector3 pivotAxis = getOutsideNormal();
    if (getPosition() == WheelPosition::frontRight || getPosition() == WheelPosition::rearRight) {
        pivotAxis.mul(-1.0f);
    }
    if (getAngularVelocity() < 0.0f) {
        pivotAxis.mul(-1.0f);
    }

    return pivotAxis;
}

float Wheel::getSteeringAngle() {
    return _steeringAngle;
}

void Wheel::setSteeringAngle(float steeringAngle) {
    _steeringAngle = steeringAngle;
}

Vector3 Wheel::getFrontNormal() {
    return _frontNormal;
}

void Wheel::setFrontNormal(Vector3 frontNormal) {
    _frontNormal = frontNormal;
}

Vector3 Wheel::getOutsideNormal() {
    return _outsideNormal;
}

void Wheel::setOutsideNormal(Vector3 outsideNormal) {
    _outsideNormal = outsideNormal;
}

Vector3 Wheel::getCenter() {
    return _center;
}

void Wheel::setCenter(Vector3 center) {
    _center = center;
}

Vector3 Wheel::getCenterVelocity() {
    return _centerVelocity;
}

void Wheel::setCenterVelocity(Vector3 velocity) {
    _centerVelocity = velocity;
}

float Wheel::getAngularVelocity() {
    return _angularVelocity;
}

void Wheel::setAngularVelocity(float angularVelocity) {
    _angularVelocity = angularVelocity;
}

void Wheel::mulAngularVelocityBy(float coeff) {
    _angularVelocity *= coeff;
}

void Wheel::updateRotateAngle(float dt) {
    if (_position == WheelPosition::frontRight || _position == WheelPosition::rearRight) {
        _rotateAngle -= _angularVelocity * dt;
    } else {
        _rotateAngle += _angularVelocity * dt;
    }
    _rotateAngle = Math::normalizeRadians(_rotateAngle);
}

SlipRatio Wheel::getSlipRatio() {
    return _slipRatio;
}

void Wheel::setSlipRatio(SlipRatio slipRatio) {
    _slipRatio = slipRatio;
}

float Wheel::getSlipAngle() {
    return _slipAngle;
}

void Wheel::setSlipAngle(float slipAngle) {
    _slipAngle = slipAngle;
}

float Wheel::getAccumulatedDeflection() {
    return _accumulatedDeflection;
}

void Wheel::setAccumulatedDeflection(float accumulatedDeflection) {
    _accumulatedDeflection = accumulatedDeflection;
}

float Wheel::getDrivenVelocity() {
    return _angularVelocity * _radius;
}

Vector3 Wheel::getLongitudinalForce() {
    return _longitudinalForce;
}

Vector3 Wheel::getLateralForce() {
    return _lateralForce;
}

Vector3 Wheel::getRollingResistanceForce() {
    return _rollingResistanceForce;
}

Vector3 Wheel::getAntiSpinTorque() {
    return _antiSpinTorque;
}

float Wheel::getLongitudinalForceBeforeNormalize() {
    return _longitudinalForceBeforeNormalize;
}

float Wheel::getLateralForceBeforeNormalize() {
    return _lateralForceBeforeNormalize;
}

float Wheel::getSmokeRate() {
    return _smokeRate;
}

void Wheel::setForces(
    Vector3 longitudinalForce,
    Vector3 lateralForce,
    Vector3 rollingResistanceForce,
    Vector3 antiSpinTorque,
    float longitudinalForceBeforeNormalize,
    float lateralForceBeforeNormalize) {
    _longitudinalForce = longitudinalForce;
    _lateralForce = lateralForce;
    _rollingResistanceForce = rollingResistanceForce;
    _antiSpinTorque = antiSpinTorque;
    _longitudinalForceBeforeNormalize = longitudinalForceBeforeNormalize;
    _lateralForceBeforeNormalize = lateralForceBeforeNormalize;
}

void Wheel::mulLongitudinalForceBy(float coeff) {
    _longitudinalForce.mul(coeff);
}

void Wheel::clearAllForces() {
    _longitudinalForce.setZero();
    _lateralForce.setZero();
    _rollingResistanceForce.setZero();
    _antiSpinTorque.setZero();
    _longitudinalForceBeforeNormalize = 0.0f;
    _lateralForceBeforeNormalize = 0.0f;
}

void Wheel::calculateAngularVelocityByLinear(float vehicleFrontLinearVelocity, float brakeRatio) {
    if (!_hasGroundContact) return;
    bool lockedByBrakes = !isSpinning() && brakeRatio > 0.0f;
    if (lockedByBrakes) return;
    float destinationAngularVelocity = vehicleFrontLinearVelocity / getRadius();
    _angularVelocity = SmoothValue<float>::getUpdated(_angularVelocity, destinationAngularVelocity, 1.0f);
}

void Wheel::calculateSmokeRate(float vehicleLinearVelocity, float brakeRatio) {
    // TODO вынести в слой логики
    _smokeRate = 0.0f;
    if (!_hasGroundContact) return;
    if (isSpinning() && _angularVelocity > 2.0f * Math::pi) {
        const float min = _data.minSmokeRateSlipRatio;
        const float max = _data.maxSmokeRateSlipRatio;
        _smokeRate = (_slipRatio.value - min) / (max - min);
        _smokeRate = Numeric::clamp(_smokeRate, 0.0f, 1.0f);
    } else if (brakeRatio > 0.0f && Math::abs(vehicleLinearVelocity) > _data.minLinearVelocityForSmokeBlockedWheel) {
        _smokeRate = _data.smokeRateBlockedWheel; // blocked by brakes
    }
    if (_smokeRate < 1.0f) {
        Vector3 projCenterVelocity = _groundPrimitive->getProjectedVector(_centerVelocity);
        float projCenterVelocityLength = projCenterVelocity.getLength();
        if (!Numeric::floatEquals(projCenterVelocityLength, 0.0f, Constants::linearVelocityEps)) {
            float dotProduct = projCenterVelocity.dotProduct(_frontNormal) / projCenterVelocityLength;
            float skidRate = (1.0f - Math::abs(dotProduct)) * Numeric::clamp(projCenterVelocityLength, 0.0f, 1.0f);
            _smokeRate += skidRate;
        }
    }
    _smokeRate = Numeric::clamp(_smokeRate, 0.0f, 1.0f);
}

bool Wheel::hasGroundContact() {
    return _hasGroundContact;
}

void Wheel::setGroundContact(bool value) {
    _gotGroundContactThisFrame = !_hasGroundContact && value;
    _hasGroundContact = value;
}

bool Wheel::gotGroundContactThisFrame() {
    return _gotGroundContactThisFrame;
}

Vector3 Wheel::getGroundContactPoint() {
    return _groundContactPoint; // точка находится посередине ширины колеса
}

WorldPrimitive* Wheel::getGroundPrimitive() {
    return _groundPrimitive;
}

void Wheel::setGroundContactPoint(Vector3 groundPoint, WorldPrimitive* groundPrimitive) {
    _groundContactPoint = groundPoint;
    _groundPrimitive = groundPrimitive;
}

bool Wheel::isFrozen() {
    return
        _hasGroundContact &&
        Numeric::floatEquals(_angularVelocity, 0.0f, Constants::angularVelocityEps) &&
        Numeric::floatEquals(_centerVelocity.getLength(), 0.0f, Constants::linearVelocityEps);
}

bool Wheel::isSpinning() {
    return !Numeric::floatEquals(_angularVelocity, 0.0f, Constants::angularVelocityEps);
}

void Wheel::clearAllVelocitiesAndForces() {
    _angularVelocity = 0.0f;
    _slipRatio = SlipRatio();
    _slipAngle = 0.0f;
    _accumulatedDeflection = 0.0f;
    _centerVelocity.setZero();
    clearAllForces();
}

TransformMatrix4& Wheel::getModelMatrix() {
    return _modelMatrix;
}

void Wheel::calculateModelMatrix(float chassisRotateAngle, Vector3 chassisRotateAxis) {
    TransformMatrix4 chassisRotation;
    chassisRotation.rotate(chassisRotateAngle, chassisRotateAxis);
    bool isLeftWheel = _position == WheelPosition::frontLeft || _position == WheelPosition::rearLeft;
    Vector3& localOutsideNormal = isLeftWheel ? Constants::leftAxis : Constants::rightAxis;
    TransformMatrix4 angularRotate;
    angularRotate.rotate(_rotateAngle, localOutsideNormal);
    _modelMatrix.translate(_center);
    _modelMatrix.mul(chassisRotation);
    if (_steeringAngle != 0.0f) {
        TransformMatrix4 steeringRotate;
        steeringRotate.rotate(_steeringAngle, Constants::upAxis);
        _modelMatrix.mul(steeringRotate);
    }
    _modelMatrix.mul(angularRotate);
}
