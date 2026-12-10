#include <common/constants.h>
#include <lib/calc/Math.h>
#include <model/common/Camera.h>

Camera::Camera() {
    _currentView = nullptr;
    _verticalViewAngle = 0.0f;
    _horizontalViewAngle = 0.0f;
}

float Camera::getVerticalViewAngle() {
    return _verticalViewAngle;
}

Vector3 Camera::getPosition() {
    return _currentView->getPosition();
}

Vector3 Camera::getLookDirection() {
    return _currentView->getLookDirection();
}

TransformMatrix4& Camera::getViewMatrix() {
    return _viewMatrix;
}

TransformMatrix4& Camera::getProjectionMatrix() {
    return _projectionMatrix;
}

Plane& Camera::getFrustumPlane(FrustumPlanePosition position) {
    return _frustumPlanes[(int)position];
}

bool Camera::inFrustum(Vector3 point) {
    bool result = true;
    for (int i = 0; result && i < _frustumPlanes.getCount(); i++) {
        result = _frustumPlanes[i].isPointInFront(point);
    }

    return result;
}

void Camera::switchToView(CameraView& destinationView) {
    _currentView = &destinationView;
}

void Camera::update(Vehicle& vehicle) {
    setVerticalViewAngle(CommonConstants::verticalFieldOfView);
    _currentView->update(vehicle);
    calculateViewMatrix();
    calculateProjectionMatrix();
    calculateFrustumPlanes();
}

void Camera::setVerticalViewAngle(float verticalViewAngle) {
    _verticalViewAngle = verticalViewAngle;
    _horizontalViewAngle = _verticalViewAngle * CommonConstants::screenAspect;
}

void Camera::calculateViewMatrix() {
    _viewMatrix.lookAt(getPosition(), getLookDirection(), CommonConstants::upAxis);
}

void Camera::calculateProjectionMatrix() {
    _projectionMatrix.perspective(
        _verticalViewAngle, CommonConstants::screenAspect, CommonConstants::minPerspectiveDepth, CommonConstants::maxPerspectiveDepth);
}

void Camera::calculateFrustumPlanes() {
    _frustumPlanes[(int)FrustumPlanePosition::front].set(getLookDirection(), getPosition());

    Vector3 lookDirection2d = getLookDirection();
    lookDirection2d.z = 0.0f;
    lookDirection2d.normalize();

    Vector3 leftPlaneFrontNormal = Math::rotatePoint(lookDirection2d, -Math::piHalf, CommonConstants::upAxis, CommonConstants::axisOrigin);
    leftPlaneFrontNormal = Math::rotatePoint(leftPlaneFrontNormal, _horizontalViewAngle / 2.0f, CommonConstants::upAxis, CommonConstants::axisOrigin);

    Vector3 rightPlaneFrontNormal = Math::rotatePoint(lookDirection2d, Math::piHalf, CommonConstants::upAxis, CommonConstants::axisOrigin);
    rightPlaneFrontNormal = Math::rotatePoint(rightPlaneFrontNormal, -_horizontalViewAngle / 2.0f, CommonConstants::upAxis, CommonConstants::axisOrigin);

    _frustumPlanes[(int)FrustumPlanePosition::left].set(leftPlaneFrontNormal, getPosition());
    _frustumPlanes[(int)FrustumPlanePosition::right].set(rightPlaneFrontNormal, getPosition());
}
