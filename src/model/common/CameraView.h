#pragma once

#include <lib/calc/Vector3.h>
#include <lib/system.h>
#include <model/vehicle/Vehicle.h>

class CameraViewData : public Object {

public:
    Vector3 position;
    Vector3 lookDirection;
};

class CameraView : public Object {

protected:
    Vector3 _position;
    Vector3 _lookDirection;

public:
    Vector3 getPosition();
    Vector3 getLookDirection();
    virtual void update(Vehicle& vehicle) = 0;
    CameraViewData getInterpolatedTo(CameraView& destination, float factor);
};

class LeftSideCameraView : public CameraView {

protected:
    void update(Vehicle& vehicle) override;
};

class RightSideCameraView : public CameraView {

protected:
    void update(Vehicle& vehicle) override;
};

class MainCameraView : public CameraView {

protected:
    void update(Vehicle& vehicle) override;
};

class BonnetCameraView : public CameraView {

protected:
    void update(Vehicle& vehicle) override;
};

class RearCameraView : public CameraView {

protected:
    void update(Vehicle& vehicle) override;
};

class TopSideCameraView : public CameraView {

protected:
    void update(Vehicle& vehicle) override;
};

class WheelCenterCameraView : public CameraView {

protected:
    void update(Vehicle& vehicle) override;
};

class RightSideStaticCameraView : public CameraView {

protected:
    void update(Vehicle& vehicle) override;
};

class AirCameraView : public CameraView {

protected:
    void update(Vehicle& vehicle) override;
};
