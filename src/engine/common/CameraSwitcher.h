#pragma once

#include <lib/DecrementCounter.h>
#include <lib/system.h>
#include <model/common/Camera.h>
#include <model/common/CameraView.h>
#include <model/vehicle/Vehicle.h>

enum class CameraViews {
    main,
    mainClose,
    bonnet,
    ground,
    left,
    right,
    _count
};

class CameraSwitcher : public Object {

    Camera* _camera;
    CameraView* _cameraView;
    CameraView* _rearCameraView;
    int _selectedViewIndex;
    DecrementCounter<float> _rearViewDelaySec;
    bool _isRearViewActive;
    bool _isRearViewRequestedByPlayer;
    bool _isRearViewRequestedByReverseGear;
    Array<CameraView*, CameraViews::_count> _frontViews;
    Array<CameraView*, CameraViews::_count> _rearViews;
    Array<CameraSwitchModes, CameraViews::_count> _rearSwitchModes;

public:
    CameraSwitcher();
    ~CameraSwitcher();
    void init(Camera& camera, CameraViews initView);
    void switchTo(CameraViews view, CameraSwitchModes mode = CameraSwitchModes::smooth);
    void switchToNextView();
    void update(float dt);
    void changeViewForReverseGear(Vehicle& vehicle);
    void activateRearView();
    void deactivateRearView();
};
