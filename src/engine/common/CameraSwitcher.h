#pragma once

#include <lib/system.h>
#include <model/common/Camera.h>
#include <model/common/CameraView.h>

enum class CameraViews {
    main,
    bonnet,
    _count
};

class CameraSwitcher : public Object {

    Camera* _camera;
    CameraView* _cameraView;
    CameraView* _rearCameraView;
    int _selectedViewIndex;
    Array<CameraView*, CameraViews::_count> _frontViews;
    Array<CameraView*, CameraViews::_count> _rearViews;

public:
    CameraSwitcher();
    void init(Camera& camera);
    void switchTo(CameraViews view);
    void switchToNextView();
    void enableRearView();
    void disableRearView();
};
