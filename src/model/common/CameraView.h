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
    bool _isFrontView;
    Vector3 _position;
    Vector3 _lookDirection;

public:
    CameraView();
    bool isFrontView();
    Vector3 getPosition();
    Vector3 getLookDirection();
    virtual void update(Vehicle& vehicle) = 0;
    CameraViewData getInterpolatedTo(CameraView& destination, float factor);
};

class MainCameraView : public CameraView {

protected:
    void update(Vehicle& vehicle) override;
};

class RearMainCameraView : public CameraView {

public:
    RearMainCameraView();

protected:
    void update(Vehicle& vehicle) override;
};

class MainCloseCameraView : public CameraView {

protected:
    void update(Vehicle& vehicle) override;
};

class RearMainCloseCameraView : public CameraView {

public:
    RearMainCloseCameraView();

protected:
    void update(Vehicle& vehicle) override;
};

class BonnetCameraView : public CameraView {

protected:
    void update(Vehicle& vehicle) override;
};

class RearBonnetCameraView : public CameraView {

public:
    RearBonnetCameraView();

protected:
    void update(Vehicle& vehicle) override;
};

class GroundCameraView : public CameraView {

protected:
    void update(Vehicle& vehicle) override;
};

class RearGroundCameraView : public CameraView {

public:
    RearGroundCameraView();

protected:
    void update(Vehicle& vehicle) override;
};

class LeftSideCameraView : public CameraView {

protected:
    void update(Vehicle& vehicle) override;
};

class RightSideCameraView : public CameraView {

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
