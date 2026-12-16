#pragma once

#include <lib/calc/Plane.h>
#include <lib/calc/TransformMatrix4.h>
#include <lib/calc/Vector3.h>
#include <lib/system.h>
#include <model/common/CameraView.h>
#include <model/vehicle/Vehicle.h>

// для усеченной пирамиды используем только эти грани, ибо остальные в этой игре не нужны
enum class FrustumPlanePosition {
    front = 0,
    left = 1,
    right = 2,
    _count
};

enum class CameraSwitchModes {
    smooth,
    immediately
};

class Camera : public Object {

    CameraView* _sourceView;
    CameraView* _destinationView;
    float _switchTimeSec;
    Vector3 _position;
    Vector3 _lookDirection;
    float _verticalViewAngle;
    float _horizontalViewAngle;
    TransformMatrix4 _viewMatrix;
    TransformMatrix4 _projectionMatrix;
    Array<Plane, FrustumPlanePosition::_count> _frustumPlanes;

public:
    Camera();
    float getVerticalViewAngle();
    Vector3 getPosition();
    Vector3 getLookDirection();
    TransformMatrix4& getViewMatrix();
    TransformMatrix4& getProjectionMatrix();
    Plane& getFrustumPlane(FrustumPlanePosition position);
    bool inFrustum(Vector3 point);
    bool isSwitching();
    void switchToView(CameraView& view, CameraSwitchModes mode);
    void update(Vehicle& vehicle, float dt);

private:
    void setVerticalViewAngle(float verticalViewAngle);
    void calculateViewMatrix();
    void calculateProjectionMatrix();
    void calculateFrustumPlanes();
};
