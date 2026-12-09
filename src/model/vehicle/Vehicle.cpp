#pragma once

#include <common/constants.h>
#include <lib/calc/Math.h>
#include <lib/calc/UnitConverter.h>
#include <model/vehicle/Vehicle.h>

Vehicle::Vehicle() :
    _body(_rigidBody) {
    init();
}

int Vehicle::getId() {
    return _id;
}

void Vehicle::setId(int id) {
    _id = id;
    if (_id == 1) {
        _rigidBody.setCenter(Vector3(12.0f, 15.0f, 1.0f)); // TODO убрать позиции ботов в Track
        //_rigidBody.setRotation(Math::piHalf, CommonConstants::frontAxis);
    }
}

void Vehicle::init() {
    _drivingInputData.init();
    _engine.init();
    _gearbox.init();
    initWheelAndSpring(WheelPosition::frontLeft);
    initWheelAndSpring(WheelPosition::frontRight);
    initWheelAndSpring(WheelPosition::rearLeft);
    initWheelAndSpring(WheelPosition::rearRight);
    _body.init();
    _lights.init(
        _data.frontLightsColor,
        _data.rearBrakeLightColor,
        _data.rearSideLightsColor,
        _data.rearLightsMaxDistance);
    _rigidBody.init(
        CommonConstants::rightAxis,
        CommonConstants::frontAxis,
        _data.vehicleMass,
        _data.bodyMeasures,
        VehicleConstants::linearVelocityEps,
        VehicleConstants::angularVelocityEps);
    _rigidBody.setElastic(0.05f);
}

void Vehicle::initWheelAndSpring(WheelPosition position) {
    Wheel& wheel = _wheels[(int)position];
    Spring& spring = _springs[(int)position];
    wheel.init(position);
    spring.init(position, wheel.getFrontNormal(), wheel.getOutsideNormal());
}

VehicleData& Vehicle::getData() {
    return _data;
}

DrivingInputData& Vehicle::getDrivingInputData() {
    return _drivingInputData;
}

Engine& Vehicle::getEngine() {
    return _engine;
}

Gearbox& Vehicle::getGearbox() {
    return _gearbox;
}

Wheel& Vehicle::getWheel(int i) {
    return _wheels[i];
}

Wheel& Vehicle::getWheel(WheelPosition p) {
    return _wheels[(int)p];
}

Wheel& Vehicle::getDriveWheel(int i) {
    if (!Numeric::between(i, 0, VehicleConstants::oneAxleWheelsCount - 1)) throw ArgumentException();
    return _wheels[i + 2];
}

Wheel& Vehicle::getNonDriveWheel(int i) {
    if (!Numeric::between(i, 0, VehicleConstants::oneAxleWheelsCount - 1)) throw ArgumentException();
    return _wheels[i];
}

Spring& Vehicle::getSpring(int i) {
    return _springs[i];
}

Spring& Vehicle::getSpring(WheelPosition p) {
    return _springs[(int)p];
}

Body& Vehicle::getBody() {
    return _body;
}

VehicleLights& Vehicle::getLights() {
    return _lights;
}

bool Vehicle::isPlayer() {
    return _id == 0; // TODO переделать когда будут 2 игрока и сплит скрин
}

bool Vehicle::isBrakingByWheelsOrEngine() {
    return
        _drivingInputData.getBrakeRatio() > 0.0f ||
        _drivingInputData.getThrottleRatio() == 0.0f ||
        !_gearbox.isEngineAndWheelsConnected();
}

void Vehicle::applyForceAtCenter(Vector3 force) {
    _rigidBody.applyForceAtCenter(force);
}

void Vehicle::applyForceAtPoint(Vector3 force, Vector3 point) {
    _rigidBody.applyForceAtPoint(force, point);
}

void Vehicle::applyGravity() {
    Vector3 gravity = CommonConstants::gravityVector;
    gravity.mul(_data.vehicleMass);
    _rigidBody.applyForceAtCenter(gravity);
}

void Vehicle::applyTorque(Vector3 torque) {
    _rigidBody.applyTorque(torque);
}

void Vehicle::updatePosition(float dt) {
    _rigidBody.updatePosition(dt);
}

void Vehicle::resetToPrevPosition() {
    _rigidBody.resetToPrevPosition();
}

Vector3 Vehicle::getCenter() {
    return _rigidBody.getCenter();
}

void Vehicle::setCenter(Vector3 center) {
    _rigidBody.setCenter(center);
}

void Vehicle::setRotationAngle(float angle) {
    _rigidBody.setRotation(angle, getChassisUpNormal());
}

Vector3 Vehicle::getChassisRightNormal() {
    return _rigidBody.getCoordinateAxes().getRightAxis();
}

Vector3 Vehicle::getChassisFrontNormal() {
    return _rigidBody.getCoordinateAxes().getFrontAxis();
}

Vector3 Vehicle::getChassisUpNormal() {
    return _rigidBody.getCoordinateAxes().getUpAxis();
}

float Vehicle::getChassisRotateAngle() {
    return _rigidBody.getRotateAngle();
}

Vector3 Vehicle::getChassisRotateAxis() {
    return _rigidBody.getRotateAxis();
}

TransformMatrix4& Vehicle::getModelMatrix() {
    return _rigidBody.getModelMatrix();
}

Vector3 Vehicle::getLinearVelocity() {
    return _rigidBody.getLinearVelocity();
}

Vector3 Vehicle::getAngularVelocity() {
    return _rigidBody.getAngularVelocity();
}

void Vehicle::calculatePositionForAllSprings() {
    TransformMatrix4& vehicleModelMatrix = getModelMatrix();
    for (int i = 0; i < VehicleConstants::wheelsCount; i++) {
        Spring& spring = _springs[i];
        spring.calculatePosition(vehicleModelMatrix);
    }
}

void Vehicle::calculateLengthForAllSprings() {
    for (int i = 0; i < VehicleConstants::wheelsCount; i++) {
        Wheel& wheel = _wheels[i];
        Spring& spring = _springs[i];
        spring.calculateLength(wheel.getCenter());
    }
}

void Vehicle::calculateCenterVelocityForAllWheels() {
    for (int i = 0; i < VehicleConstants::wheelsCount; i++) {
        Wheel& wheel = _wheels[i];
        Vector3 centerVelocity = _rigidBody.getVelocityAtPoint(wheel.getCenter());
        wheel.setCenterVelocity(centerVelocity);
    }
}

void Vehicle::calculateModelMatrixForAllWheels() {
    float chassisRotateAngle = getChassisRotateAngle();
    Vector3 chassisRotateAxis = getChassisRotateAxis();
    for (int i = 0; i < VehicleConstants::wheelsCount; i++) {
        getWheel(i).calculateModelMatrix(chassisRotateAngle, chassisRotateAxis);
    }
}

void Vehicle::calculateBodyPosition() {
    _body.calculateBox(_rigidBody.getCenter(), getChassisRightNormal(), getChassisFrontNormal(), getChassisUpNormal());
}

void Vehicle::updateLights(float dt) {
    Vector3 frontCenterPoint = _rigidBody.getCenter();
    Vector3 rearCenterPoint = _rigidBody.getCenter();
    frontCenterPoint.addMultiplied(getChassisFrontNormal(), _data.bodyMeasures.yLength / 2.0f);
    rearCenterPoint.subMultiplied(getChassisFrontNormal(), _data.bodyMeasures.yLength / 2.0f);
    _lights.calculatePosition(getChassisRightNormal(), getChassisFrontNormal(), getChassisUpNormal(), frontCenterPoint, rearCenterPoint);
    _lights.update(_drivingInputData.getBrakeRatio(), dt);
}

float Vehicle::getAverageDriveWheelsRpm() {
    float wheelsAngularVelocity = 0.0f;
    for (int i = 0; i < VehicleConstants::oneAxleWheelsCount; i++) {
        Wheel& wheel = getDriveWheel(i);
        wheelsAngularVelocity += wheel.getAngularVelocity();
    }
    float averageWheelsRpm = UnitConverter::angularVelocityToRpm(wheelsAngularVelocity) / VehicleConstants::oneAxleWheelsCount;
    // итоговая скорость может быть отрицательной если машинка едет назад

    return averageWheelsRpm;
}

bool Vehicle::allWheelsHaveGroundContact() {
    bool result = true;
    for (int i = 0; result && i < VehicleConstants::wheelsCount; i++) {
        result = _wheels[i].hasGroundContact();
    }

    return result;
}

bool Vehicle::isFrozen() {
    return
        !_drivingInputData.anyInput() &&
        Numeric::floatEquals(_rigidBody.getLinearVelocity().getLength(), 0.0f, VehicleConstants::linearVelocityEps) &&
        Numeric::floatEquals(_rigidBody.getAngularVelocity().getLength(), 0.0f, VehicleConstants::angularVelocityEps) &&
        _wheels[(int)WheelPosition::frontLeft].isFrozen() &&
        _wheels[(int)WheelPosition::frontRight].isFrozen() &&
        _wheels[(int)WheelPosition::rearLeft].isFrozen() &&
        _wheels[(int)WheelPosition::rearRight].isFrozen() &&
        _springs[(int)WheelPosition::frontLeft].isFrozen() &&
        _springs[(int)WheelPosition::frontRight].isFrozen() &&
        _springs[(int)WheelPosition::rearLeft].isFrozen() &&
        _springs[(int)WheelPosition::rearRight].isFrozen();
}

void Vehicle::clearAllVelocitiesAndForces() {
    _rigidBody.setLinearVelocity(Vector3());
    _rigidBody.setAngularVelocity(Vector3());
    for (int i = 0; i < VehicleConstants::wheelsCount; i++) {
        Wheel& wheel = getWheel(i);
        wheel.clearAllVelocitiesAndForces();
    }
}

void Vehicle::moveByVector(Vector3 v) {
    Collection<Vector3>& bodyPoints = _body.getPoints();
    for (int i = 0; i < bodyPoints.getCount(); i++) bodyPoints[i].add(v);
    Vector3 newCenter = getCenter();
    newCenter.add(v);
    setCenter(newCenter);
}

void Vehicle::calculateVelocitiesAfterCollisionToBarrier(Vector3 collisionPoint, Vector3 collisionNormalToVehicle) {
    _rigidBody.calculateVelocitiesAfterCollisionToUnmovableBody(collisionPoint, collisionNormalToVehicle);
}

void Vehicle::calculateVelocitiesAfterCollisionToAnotherVehicle(Vector3 collisionPoint, Vector3 collisionNormalToVehicle, Vehicle& anotherVehicle) {
    _rigidBody.calculateVelocitiesAfterCollisionToAnotherBody(collisionPoint, collisionNormalToVehicle, anotherVehicle._rigidBody);
}

void Vehicle::calculateWheelSmokeRate() {
    float linearVelocity = getLinearVelocity().getLength();
    float brakeRatio = _drivingInputData.getBrakeRatio();
    for (int i = 0; i < VehicleConstants::wheelsCount; i++) {
        getWheel(i).calculateSmokeRate(linearVelocity, brakeRatio);
    }
}
