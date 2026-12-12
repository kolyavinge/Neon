#include <common/constants.h>
#include <engine/common/CameraSwitcher.h>
#include <model/vehicle/Gear.h>

CameraSwitcher::CameraSwitcher() {
    _camera = nullptr;
    _cameraView = nullptr;
    _rearCameraView = nullptr;
    _selectedViewIndex = -1;
    _rearViewDelaySec = 0.0f;
    _rearViewActiveMode = RearViewActiveModes::notActive;
    _deactivateRearViewRequest = false;
    _frontViews[(int)CameraViews::main] = new MainCameraView();
    _frontViews[(int)CameraViews::mainClose] = new MainCloseCameraView();
    _frontViews[(int)CameraViews::bonnet] = new BonnetCameraView();
    _frontViews[(int)CameraViews::ground] = new GroundCameraView();
    _rearViews[(int)CameraViews::main] = new RearMainCameraView();
    _rearViews[(int)CameraViews::mainClose] = new RearMainCloseCameraView();
    _rearViews[(int)CameraViews::bonnet] = new RearBonnetCameraView();
    _rearViews[(int)CameraViews::ground] = new RearGroundCameraView();
    _rearSwitchModes[(int)CameraViews::main] = CameraSwitchModes::smooth;
    _rearSwitchModes[(int)CameraViews::mainClose] = CameraSwitchModes::smooth;
    _rearSwitchModes[(int)CameraViews::bonnet] = CameraSwitchModes::smooth;
    _rearSwitchModes[(int)CameraViews::ground] = CameraSwitchModes::immediately;
}

void CameraSwitcher::init(Camera& camera, CameraViews initView) {
    _camera = &camera;
    switchTo(initView, CameraSwitchModes::immediately);
}

void CameraSwitcher::switchTo(CameraViews view, CameraSwitchModes mode) {
    if (_rearViewActiveMode == RearViewActiveModes::notActive) {
        _selectedViewIndex = (int)view;
        _cameraView = _frontViews[(int)view];
        _rearCameraView = nullptr;
        _camera->switchToView(*_cameraView, mode);
    }
}

void CameraSwitcher::switchToNextView() {
    if (_rearViewActiveMode == RearViewActiveModes::notActive) {
        _selectedViewIndex++;
        if (_selectedViewIndex == (int)CameraViews::_count) {
            _selectedViewIndex = 0;
        }
        switchTo((CameraViews)_selectedViewIndex);
    }
}

void CameraSwitcher::update(float dt) {
    _rearViewDelaySec -= dt;
    if (_rearViewDelaySec < 0.0f) _rearViewDelaySec = 0.0f;
    if (_deactivateRearViewRequest && _rearViewDelaySec == 0.0f) {
        _rearCameraView = nullptr;
        _camera->switchToView(*_cameraView, _rearSwitchModes[_selectedViewIndex]);
        _deactivateRearViewRequest = false;
        _rearViewActiveMode = RearViewActiveModes::notActive;
    }
}

void CameraSwitcher::changeViewForReverseGear(Vehicle& vehicle) {
    if (_rearViewActiveMode == RearViewActiveModes::byReverseGear) {
        if (vehicle.getGearbox().getCurrentGear() > Gear::neutral &&
            vehicle.getLinearVelocity().getLengthSquared() > GameConstants::cameraRearViewChangeMinVelocitySquared) {
            _deactivateRearViewRequest = true;
        }
    } else {
        if (vehicle.getGearbox().getCurrentGear() == Gear::reverse &&
            vehicle.getLinearVelocity().getLengthSquared() > GameConstants::cameraRearViewChangeMinVelocitySquared) {
            activateRearView();
            // даже если вид назад включен игроком, все равно присвоем byReverseGear
            // чтобы игрок не мог его отключить пока едет назад
            _rearViewActiveMode = RearViewActiveModes::byReverseGear;
        }
    }
}

void CameraSwitcher::activateRearView() {
    // включить вид назад по запросу игрока
    if (_rearViewActiveMode == RearViewActiveModes::notActive) {
        _rearCameraView = _rearViews[_selectedViewIndex];
        _camera->switchToView(*_rearCameraView, _rearSwitchModes[_selectedViewIndex]);
        _rearViewDelaySec = GameConstants::cameraRearViewMinDelaySec;
        _rearViewActiveMode = RearViewActiveModes::byPlayer;
    }
}

void CameraSwitcher::deactivateRearView() {
    // отключить вид назад по запросу игрока
    if (_rearViewActiveMode == RearViewActiveModes::byPlayer) {
        _deactivateRearViewRequest = true;
    }
}
