#include <common/constants.h>
#include <lib/calc/Math.h>
#include <lib/calc/Vector3.h>
#include <model/common/CameraView.h>

CameraView::CameraView() {
    _isFrontView = true;
}

bool CameraView::isFrontView() {
    return _isFrontView;
}

Vector3 CameraView::getPosition() {
    return _position;
}

Vector3 CameraView::getLookDirection() {
    return _lookDirection;
}

CameraViewData CameraView::getInterpolatedTo(CameraView& destination, float factor) {
    CameraViewData result;

    result.position = Math::lerp(_position, destination._position, factor);

    Vector3 axis;
    float currentAngle, endAngle;
    if (isFrontView() && destination.isFrontView()) {
        axis = Vector3::getAxisOrZero(_lookDirection, destination._lookDirection);
        float dot = Numeric::clamp(_lookDirection.dotProduct(destination._lookDirection), 0.0f, 1.0f);
        endAngle = Math::arccos(dot);
    } else { // rear view
        axis = isFrontView() && !destination.isFrontView() ? CommonConstants::upAxis : CommonConstants::downAxis;
        endAngle = Math::pi;
    }
    currentAngle = Math::smoothstep2(0.0f, endAngle, factor);
    result.lookDirection = Math::rotatePoint(_lookDirection, currentAngle, axis, CommonConstants::axisOrigin);

    return result;
}

// все игровые камеры. реализации CameraView.

void MainCameraView::update(Vehicle& vehicle) {
    _position = vehicle.getCenter();
    _position.subMultiplied(vehicle.getChassisFrontNormal(), 5.5f);
    _position.addMultiplied(CommonConstants::upAxis, 2.5f);
    Vector3 cameraRightNormal = Vector3::getRightNormal(vehicle.getChassisFrontNormal(), CommonConstants::upAxis);
    _lookDirection = vehicle.getChassisFrontNormal();
    _lookDirection = Math::rotatePoint(_lookDirection, -0.25f, cameraRightNormal, CommonConstants::axisOrigin);
}

RearMainCameraView::RearMainCameraView() {
    _isFrontView = false;
}

void RearMainCameraView::update(Vehicle& vehicle) {
    _position = vehicle.getCenter();
    _position.addMultiplied(vehicle.getChassisFrontNormal(), 6.0f);
    _position.addMultiplied(CommonConstants::upAxis, 2.5f);
    Vector3 cameraRightNormal = Vector3::getRightNormal(vehicle.getChassisFrontNormal(), CommonConstants::upAxis);
    _lookDirection = vehicle.getChassisFrontNormal();
    _lookDirection.mul(-1.0f);
    _lookDirection = Math::rotatePoint(_lookDirection, 0.25f, cameraRightNormal, CommonConstants::axisOrigin);
}

void MainCloseCameraView::update(Vehicle& vehicle) {
    _position = vehicle.getCenter();
    _position.subMultiplied(vehicle.getChassisFrontNormal(), 4.0f);
    _position.addMultiplied(CommonConstants::upAxis, 1.5f);
    Vector3 cameraRightNormal = Vector3::getRightNormal(vehicle.getChassisFrontNormal(), CommonConstants::upAxis);
    _lookDirection = vehicle.getChassisFrontNormal();
    _lookDirection = Math::rotatePoint(_lookDirection, -0.25f, cameraRightNormal, CommonConstants::axisOrigin);
}

RearMainCloseCameraView::RearMainCloseCameraView() {
    _isFrontView = false;
}

void RearMainCloseCameraView::update(Vehicle& vehicle) {
    _position = vehicle.getCenter();
    _position.addMultiplied(vehicle.getChassisFrontNormal(), 4.5f);
    _position.addMultiplied(CommonConstants::upAxis, 1.5f);
    Vector3 cameraRightNormal = Vector3::getRightNormal(vehicle.getChassisFrontNormal(), CommonConstants::upAxis);
    _lookDirection = vehicle.getChassisFrontNormal();
    _lookDirection.mul(-1.0f);
    _lookDirection = Math::rotatePoint(_lookDirection, 0.25f, cameraRightNormal, CommonConstants::axisOrigin);
}

void BonnetCameraView::update(Vehicle& vehicle) {
    _position = vehicle.getCenter();
    _position.subMultiplied(vehicle.getChassisFrontNormal(), 0.12f);
    _position.addMultiplied(CommonConstants::upAxis, 0.55f);
    _lookDirection = vehicle.getChassisFrontNormal();
    _lookDirection = Math::rotatePoint(_lookDirection, -0.1f, vehicle.getChassisRightNormal(), CommonConstants::axisOrigin);
}

RearBonnetCameraView::RearBonnetCameraView() {
    _isFrontView = false;
}

void RearBonnetCameraView::update(Vehicle& vehicle) {
    _position = vehicle.getCenter();
    _position.subMultiplied(vehicle.getChassisFrontNormal(), 0.7f);
    _position.addMultiplied(CommonConstants::upAxis, 0.55f);
    _lookDirection = vehicle.getChassisFrontNormal();
    _lookDirection.mul(-1.0f);
    _lookDirection = Math::rotatePoint(_lookDirection, 0.1f, vehicle.getChassisRightNormal(), CommonConstants::axisOrigin);
}

void GroundCameraView::update(Vehicle& vehicle) {
    Collection<Vector3>& bodyPoints = vehicle.getBody().getPoints();
    _position = bodyPoints[Box3dPoint::bottomUpLeft].getMiddleTo(bodyPoints[Box3dPoint::topUpRight]);
    _lookDirection = vehicle.getChassisFrontNormal();
}

RearGroundCameraView::RearGroundCameraView() {
    _isFrontView = false;
}

void RearGroundCameraView::update(Vehicle& vehicle) {
    Collection<Vector3>& bodyPoints = vehicle.getBody().getPoints();
    _position = bodyPoints[Box3dPoint::bottomDownLeft].getMiddleTo(bodyPoints[Box3dPoint::topDownRight]);
    _lookDirection = vehicle.getChassisFrontNormal();
    _lookDirection.mul(-1.0f);
}

void LeftSideCameraView::update(Vehicle& vehicle) {
    _position = vehicle.getCenter();
    Vector3 cameraRightNormal = Vector3::getRightNormal(vehicle.getChassisFrontNormal(), CommonConstants::upAxis);
    _position.addMultiplied(vehicle.getChassisFrontNormal(), 1.0f);
    _position.subMultiplied(cameraRightNormal, 6.0f);
    _position.addMultiplied(CommonConstants::upAxis, 2.0f);
    _lookDirection = cameraRightNormal;
    _lookDirection = Math::rotatePoint(_lookDirection, 0.2f, vehicle.getChassisFrontNormal(), CommonConstants::axisOrigin);
}

void RightSideCameraView::update(Vehicle& vehicle) {
    _position = vehicle.getCenter();
    Vector3 cameraRightNormal = Vector3::getRightNormal(vehicle.getChassisFrontNormal(), CommonConstants::upAxis);
    _position.addMultiplied(vehicle.getChassisFrontNormal(), 1.0f);
    _position.addMultiplied(cameraRightNormal, 6.0f);
    _position.addMultiplied(CommonConstants::upAxis, 2.0f);
    _lookDirection = cameraRightNormal;
    _lookDirection.mul(-1.0f);
    _lookDirection = Math::rotatePoint(_lookDirection, -0.2f, vehicle.getChassisFrontNormal(), CommonConstants::axisOrigin);
}

void TopSideCameraView::update(Vehicle& vehicle) {
    _position = vehicle.getCenter();
    _position.addMultiplied(vehicle.getChassisFrontNormal(), 1.0f);
    _position.addMultiplied(CommonConstants::upAxis, 6.0f);
    _lookDirection.set(0.0f, 0.01f, -1.0f);
}

void WheelCenterCameraView::update(Vehicle& vehicle) {
    _position = vehicle.getWheel(1).getCenter();
    _position.addMultiplied(vehicle.getChassisRightNormal(), 1.5f);
    _lookDirection = vehicle.getChassisRightNormal();
    _lookDirection.mul(-1.0f);
}

void RightSideStaticCameraView::update(Vehicle& vehicle) {
    _position = vehicle.getCenter();
    _position.addMultiplied(CommonConstants::rightAxis, 6.0f);
    _position.addMultiplied(CommonConstants::upAxis, 1.0f);
    _lookDirection = CommonConstants::rightAxis;
    _lookDirection.mul(-1.0f);
}

void AirCameraView::update(Vehicle& vehicle) {
    _position = vehicle.getCenter();
    _position.addMultiplied(CommonConstants::upAxis, 10.0f);
    _lookDirection = CommonConstants::upAxis;
    _lookDirection.mul(-1.0f);
    _lookDirection.y += 0.001f;
}
