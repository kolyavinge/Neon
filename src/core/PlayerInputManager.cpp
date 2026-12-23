#include <common/Constants.h>
#include <core/PlayerInputManager.h>
#include <lib/calc/Math.h>
#include <model/vehicle/DrivingInputData.h>
#include <model/vehicle/VehicleData.h>
#include <model/vehicle/Wheel.h>

PlayerInputManager::PlayerInputManager(
    InputManager& inputManager,
    CameraSwitcher& cameraSwitcher) :
    _inputManager(inputManager),
    _cameraSwitcher(cameraSwitcher) {
}

void PlayerInputManager::update(Vehicle& vehicle, float dt) {
    DrivingInputData& inputData = vehicle.getDrivingInputData();

    // steering
    if (_inputManager.keyboard.isKeyPressedOrHeld(Keys::a) ||
        _inputManager.keyboard.isKeyPressedOrHeld(Keys::left) ||
        _inputManager.joystick.isKeyPressedOrHeld(Keys::left)) {
        inputData.setSteeringRatio(-1.0f);
    } else if (
        _inputManager.keyboard.isKeyPressedOrHeld(Keys::d) ||
        _inputManager.keyboard.isKeyPressedOrHeld(Keys::right) ||
        _inputManager.joystick.isKeyPressedOrHeld(Keys::right)) {
        inputData.setSteeringRatio(1.0f);
    } else {
        inputData.setSteeringRatio(0.0f);
    }

    // throttle
    if (_inputManager.keyboard.isKeyPressedOrHeld(Keys::w) ||
        _inputManager.joystick.isKeyPressedOrHeld(Keys::button3)) {
        //float throttleRatio = getOptimalThrottleRatio(vehicle); // TODO пока алгоритм нормально не работает
        float throttleRatio = 1.0f;
        inputData.setThrottleRatio(throttleRatio);
    } else if (
        _inputManager.keyboard.isKeyPressedOrHeld(Keys::r) ||
        _inputManager.joystick.isKeyPressedOrHeld(Keys::button2)) {
        inputData.setThrottleRatio(1.0f);
    } else if (_inputManager.keyboard.isKeyUnpressed(Keys::w) && _inputManager.keyboard.isKeyUnpressed(Keys::r)) {
        inputData.setThrottleRatio(0.0f);
    }

    // braking
    if (_inputManager.keyboard.isKeyPressedOrHeld(Keys::s) ||
        _inputManager.joystick.isKeyPressedOrHeld(Keys::button4)) {
        float brakeRatio = getOptimalBrakeRatio(vehicle);
        inputData.setBrakeRatio(brakeRatio);
    } else {
        inputData.setBrakeRatio(0.0f);
    }

    // gear shifting
    inputData.resetShifting();
    if (_inputManager.keyboard.isKeyPressed(Keys::up) ||
        _inputManager.joystick.isKeyPressed(Keys::button6)) {
        inputData.shiftUp();
    } else if (
        _inputManager.keyboard.isKeyPressed(Keys::down) ||
        _inputManager.joystick.isKeyPressed(Keys::button5)) {
        inputData.shiftDown();
    }

    if (_inputManager.keyboard.isKeyPressed(Keys::z)) {
        Gearbox& gearbox = vehicle.getGearbox();
        gearbox.setKind(gearbox.getKind() == GearboxKind::manual ? GearboxKind::automatic : GearboxKind::manual);
    }

    // camera
    if (_inputManager.keyboard.isKeyPressed(Keys::number1)) {
        _cameraSwitcher.switchTo(CameraViews::main);
    } else if (_inputManager.keyboard.isKeyPressed(Keys::number2)) {
        _cameraSwitcher.switchTo(CameraViews::mainClose);
    } else if (_inputManager.keyboard.isKeyPressed(Keys::number3)) {
        _cameraSwitcher.switchTo(CameraViews::bonnet);
    } else if (_inputManager.keyboard.isKeyPressed(Keys::number4)) {
        _cameraSwitcher.switchTo(CameraViews::ground);
    } else if (_inputManager.keyboard.isKeyPressed(Keys::number9)) {
        _cameraSwitcher.switchTo(CameraViews::left);
    } else if (_inputManager.keyboard.isKeyPressed(Keys::number0)) {
        _cameraSwitcher.switchTo(CameraViews::right);
    }

    if (_inputManager.joystick.isKeyPressed(Keys::button1)) {
        _cameraSwitcher.switchToNextView();
    }

    // rear view
    if (_inputManager.keyboard.isKeyPressed(Keys::space) ||
        _inputManager.joystick.isKeyPressed(Keys::button8)) {
        _cameraSwitcher.activateRearView();
    } else if (
        _inputManager.keyboard.isKeyReleased(Keys::space) ||
        _inputManager.joystick.isKeyReleased(Keys::button8)) {
        _cameraSwitcher.deactivateRearView();
    }

    // debug only
    if (_inputManager.keyboard.isKeyPressed(Keys::e)) {
        inputData.addThrottleRatio(0.1f);
    } else if (_inputManager.keyboard.isKeyPressed(Keys::q)) {
        inputData.addThrottleRatio(-0.1f);
    }
    // debug only

    inputData.update(dt);
}

float PlayerInputManager::getOptimalThrottleRatio(Vehicle& vehicle) {
    float throttleRatio = vehicle.getDrivingInputData().getThrottleRatio();
    VehicleData& data = vehicle.getData();
    float averageSlipRatio =
        (vehicle.getDriveWheel(0).getSlipRatio().value + vehicle.getDriveWheel(1).getSlipRatio().value) / (float)Constants::oneAxleWheelsCount;
    if (averageSlipRatio < data.optimalSlipRatioFrom) {
        throttleRatio += 0.1f;
    } else if (averageSlipRatio > data.optimalSlipRatioTo) {
        throttleRatio -= 0.01f;
    }
    throttleRatio = Numeric::clamp(throttleRatio, 0.2f, 1.0f);

    return throttleRatio;
}

float PlayerInputManager::getOptimalBrakeRatio(Vehicle& vehicle) {
    float brakeRatio = vehicle.getDrivingInputData().getBrakeRatio();
    VehicleData& data = vehicle.getData();
    float averageSlipRatio = 0.0f;
    for (int i = 0; i < Constants::wheelsCount; i++) {
        averageSlipRatio += Math::abs(vehicle.getWheel(i).getSlipRatio().value);
    }
    averageSlipRatio /= (float)Constants::wheelsCount;
    if (averageSlipRatio < data.optimalSlipRatioFrom) {
        brakeRatio += 0.01f;
    } else if (averageSlipRatio > data.optimalSlipRatioTo) {
        brakeRatio -= 0.01f;
    }
    brakeRatio = Numeric::clamp(brakeRatio, 0.1f, 1.0f);

    return brakeRatio;
}
