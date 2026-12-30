#include <common/Constants.h>
#include <engine/common/CameraSwitcher.h>
#include <model/vehicle/Gear.h>

CameraSwitcher::CameraSwitcher() {
    _camera = nullptr;
    _cameraView = nullptr;
    _rearCameraView = nullptr;
    _selectedViewIndex = -1;
    _rearViewDelaySec.set(Constants::cameraRearViewMinDelaySec);
    _isRearViewActive = false;
    _isRearViewRequestedByPlayer = false;
    _isRearViewRequestedByReverseGear = false;

    _frontViews[(int)CameraViews::main] = new MainCameraView();
    _frontViews[(int)CameraViews::mainClose] = new MainCloseCameraView();
    _frontViews[(int)CameraViews::bonnet] = new BonnetCameraView();
    _frontViews[(int)CameraViews::ground] = new GroundCameraView();
    _frontViews[(int)CameraViews::left] = new LeftSideCameraView();
    _frontViews[(int)CameraViews::right] = new RightSideCameraView();

    _rearViews[(int)CameraViews::main] = new RearMainCameraView();
    _rearViews[(int)CameraViews::mainClose] = new RearMainCloseCameraView();
    _rearViews[(int)CameraViews::bonnet] = new RearBonnetCameraView();
    _rearViews[(int)CameraViews::ground] = new RearGroundCameraView();
    _rearViews[(int)CameraViews::left] = new RearMainCameraView();
    _rearViews[(int)CameraViews::right] = new RearMainCameraView();

    _rearSwitchModes[(int)CameraViews::main] = CameraSwitchModes::smooth;
    _rearSwitchModes[(int)CameraViews::mainClose] = CameraSwitchModes::smooth;
    _rearSwitchModes[(int)CameraViews::bonnet] = CameraSwitchModes::smooth;
    _rearSwitchModes[(int)CameraViews::ground] = CameraSwitchModes::immediately;
    _rearSwitchModes[(int)CameraViews::left] = CameraSwitchModes::smooth;
    _rearSwitchModes[(int)CameraViews::right] = CameraSwitchModes::smooth;
}

CameraSwitcher::~CameraSwitcher() {
    for (int i = 0; i < _frontViews.getCount(); i++) {
        delete _frontViews[i];
    }
    for (int i = 0; i < _rearViews.getCount(); i++) {
        delete _rearViews[i];
    }
}

void CameraSwitcher::init(Camera& camera, CameraViews initView) {
    _camera = &camera;
    switchTo(initView, CameraSwitchModes::immediately);
}

void CameraSwitcher::switchTo(CameraViews view, CameraSwitchModes mode) {
    if (!_isRearViewActive) {
        _selectedViewIndex = (int)view;
        _cameraView = _frontViews[(int)view];
        _rearCameraView = nullptr;
        _camera->switchToView(*_cameraView, mode);
    }
}

void CameraSwitcher::switchToNextView() {
    if (!_isRearViewActive) {
        _selectedViewIndex++;
        if (_selectedViewIndex == (int)CameraViews::_count) {
            _selectedViewIndex = 0;
        }
        switchTo((CameraViews)_selectedViewIndex);
    }
}

void CameraSwitcher::update(float dt) {
    _rearViewDelaySec.decreaseBy(dt);
    if (_isRearViewActive) {
        if (!_isRearViewRequestedByPlayer && !_isRearViewRequestedByReverseGear && _rearViewDelaySec.isExceeded()) {
            _rearCameraView = nullptr;
            _camera->switchToView(*_cameraView, _rearSwitchModes[_selectedViewIndex]);
            _isRearViewActive = false;
        }
    } else {
        if (_isRearViewRequestedByPlayer || _isRearViewRequestedByReverseGear) {
            _rearCameraView = _rearViews[_selectedViewIndex];
            _camera->switchToView(*_rearCameraView, _rearSwitchModes[_selectedViewIndex]);
            _rearViewDelaySec.reset();
            _isRearViewActive = true;
        }
    }
}

void CameraSwitcher::changeViewForReverseGear(Vehicle& vehicle) {
    if (vehicle.getGearbox().getCurrentGear() == Gear::reverse &&
        vehicle.getLinearVelocity().getLengthSquared() > Constants::cameraRearViewChangeMinVelocitySquared) {
        _isRearViewRequestedByReverseGear = true;
    } else if (vehicle.getGearbox().getCurrentGear() >= Gear::first &&
        vehicle.getLinearVelocity().getLengthSquared() > Constants::cameraRearViewChangeMinVelocitySquared) {
        _isRearViewRequestedByReverseGear = false;
    }
}

void CameraSwitcher::activateRearView() {
    _isRearViewRequestedByPlayer = true;
}

void CameraSwitcher::deactivateRearView() {
    _isRearViewRequestedByPlayer = false;
}
