#pragma once

#include <lib/system.h>
#include <model/common/Camera.h>
#include <model/common/CameraView.h>
#include <model/vehicle/Vehicle.h>

enum class CameraViews {
    main,
    mainClose,
    bonnet,
    ground,
    _count
};

class CameraSwitcher : public Object {

    enum class RearViewActiveModes {
        byPlayer,      // вид назад включил игрок
        byReverseGear, // включен автоматически при езде назад
        notActive      // не включен
    };

    Camera* _camera;
    CameraView* _cameraView;
    CameraView* _rearCameraView;
    int _selectedViewIndex;
    float _rearViewDelaySec;
    RearViewActiveModes _rearViewActiveMode;
    bool _deactivateRearViewRequest;
    Array<CameraView*, CameraViews::_count> _frontViews;
    Array<CameraView*, CameraViews::_count> _rearViews;
    Array<CameraSwitchModes, CameraViews::_count> _rearSwitchModes;

public:
    CameraSwitcher();
    void init(Camera& camera, CameraViews initView);
    void switchTo(CameraViews view, CameraSwitchModes mode = CameraSwitchModes::smooth);
    void switchToNextView();
    void update(float dt);
    void changeViewForReverseGear(Vehicle& vehicle);
    void activateRearView();
    void deactivateRearView();
};
