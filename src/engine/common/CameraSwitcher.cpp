#include <engine/common/CameraSwitcher.h>

CameraSwitcher::CameraSwitcher() {
    _camera = nullptr;
    _cameraView = nullptr;
    _rearCameraView = nullptr;
    _selectedViewIndex = -1;
    _frontViews[(int)CameraViews::main] = new MainCameraView();
    _frontViews[(int)CameraViews::bonnet] = new BonnetCameraView();
    _rearViews[(int)CameraViews::main] = new RearMainCameraView();
    _rearViews[(int)CameraViews::bonnet] = new RearBonnetCameraView();
}

void CameraSwitcher::init(Camera& camera) {
    _camera = &camera;
}

void CameraSwitcher::switchTo(CameraViews view) {
    _selectedViewIndex = (int)view;
    _cameraView = _frontViews[(int)view];
    _rearCameraView = nullptr;
    _camera->switchToView(*_cameraView);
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
    _camera->switchToView(*_rearCameraView);
}

void CameraSwitcher::disableRearView() {
    _rearCameraView = nullptr;
    _camera->switchToView(*_cameraView);
}
