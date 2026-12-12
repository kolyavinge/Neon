#pragma once

#include <lib/system.h>
#include <model/common/Camera.h>
#include <model/common/CameraView.h>

enum class CameraViews {
    main,
    mainClose,
    bonnet,
    ground,
    _count
};

class CameraSwitcher : public Object {

    Camera* _camera;
    CameraView* _cameraView;
    CameraView* _rearCameraView;
    int _selectedViewIndex;
    Array<CameraView*, CameraViews::_count> _frontViews;
    Array<CameraView*, CameraViews::_count> _rearViews;
    Array<CameraSwitchMode, CameraViews::_count> _rearSwitchModes;

public:
    CameraSwitcher();
    void init(Camera& camera, CameraViews initView);
    void switchTo(CameraViews view, CameraSwitchMode mode = CameraSwitchMode::smooth);
    void switchToNextView();
    void enableRearView();
    void disableRearView();
};
