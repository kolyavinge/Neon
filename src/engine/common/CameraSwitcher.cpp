#include <engine/common/CameraSwitcher.h>

CameraSwitcher::CameraSwitcher() {
    _camera = nullptr;
    _cameraView = nullptr;
    _rearCameraView = nullptr;
    _selectedViewIndex = -1;
    _frontViews[(int)CameraViews::main] = new MainCameraView();
    _frontViews[(int)CameraViews::mainClose] = new MainCloseCameraView();
    _frontViews[(int)CameraViews::bonnet] = new BonnetCameraView();
    _frontViews[(int)CameraViews::ground] = new GroundCameraView();
    _rearViews[(int)CameraViews::main] = new RearMainCameraView();
    _rearViews[(int)CameraViews::mainClose] = new RearMainCloseCameraView();
    _rearViews[(int)CameraViews::bonnet] = new RearBonnetCameraView();
    _rearViews[(int)CameraViews::ground] = new RearGroundCameraView();
    _rearSwitchModes[(int)CameraViews::main] = CameraSwitchMode::smooth;
    _rearSwitchModes[(int)CameraViews::mainClose] = CameraSwitchMode::smooth;
    _rearSwitchModes[(int)CameraViews::bonnet] = CameraSwitchMode::smooth;
    _rearSwitchModes[(int)CameraViews::ground] = CameraSwitchMode::immediately;
}

void CameraSwitcher::init(Camera& camera, CameraViews initView) {
    _camera = &camera;
    switchTo(initView, CameraSwitchMode::immediately);
}

void CameraSwitcher::switchTo(CameraViews view, CameraSwitchMode mode) {
    _selectedViewIndex = (int)view;
    _cameraView = _frontViews[(int)view];
    _rearCameraView = nullptr;
    _camera->switchToView(*_cameraView, mode);
}

void CameraSwitcher::switchToNextView() {
    _selectedViewIndex++;
    if (_selectedViewIndex == (int)CameraViews::_count) {
        _selectedViewIndex = 0;
    }
    switchTo((CameraViews)_selectedViewIndex);
}

void CameraSwitcher::enableRearView() {
    _rearCameraView = _rearViews[_selectedViewIndex];
    _camera->switchToView(*_rearCameraView, _rearSwitchModes[_selectedViewIndex]);
}

void CameraSwitcher::disableRearView() {
    _rearCameraView = nullptr;
    _camera->switchToView(*_cameraView, _rearSwitchModes[_selectedViewIndex]);
}
