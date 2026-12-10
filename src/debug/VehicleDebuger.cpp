#include <debug/VehicleDebuger.h>
#include <iostream>
#include <lib/calc/UnitConverter.h>
#include <stdio.h>

VehicleDebuger::VehicleDebuger() {
    _tick = 0;
}

void VehicleDebuger::printDebugInfo(Vehicle& vehicle) {
    _tick++;
    if ((_tick % 10) != 0) return;

    paintText(vehicle.getDrivingInputData());
    printGear(vehicle);
    printThrottle(vehicle.getDrivingInputData());
    printBrake(vehicle.getDrivingInputData());
    //printEngineRpm(vehicle);
    //printEngineTorque(vehicle);
    //printWheelsAngularVelocity(vehicle);
    //printDiffBetweenRpmAndAngularVelocity(vehicle);
    //printSlipRatio(vehicle, true);
    //printSlipAngle(vehicle);
    //printLongitudinalForce(vehicle);
    //printLateralForce(vehicle);
    //printVehicleLinearVelocity(vehicle);
    //printVehicleAngularVelocity(vehicle);
    //printSpringForce(vehicle);
    //printSpringLengths(vehicle);
    //printSpringPositions(vehicle);
    //printWheelsGroundContactPoint(vehicle);
    //printWheelsGroundContactPointLength(vehicle);
    //printWheelsGroundContact(vehicle);
    printWheelsSmokeRate(vehicle);

    printf("\r\n");
}

void VehicleDebuger::printGear(Vehicle& vehicle) {
    printf("Gr %i", (int)vehicle.getGearbox().getCurrentGear());
    if (vehicle.getGearbox().isEngineAndWheelsConnected()) {
        printf("+");
    } else {
        printf("-");
    }
    printf("|");
}

void VehicleDebuger::printThrottle(DrivingInputData& inputData) {
    printf("Th %.2f|", inputData.getThrottleRatio());
}

void VehicleDebuger::printBrake(DrivingInputData& inputData) {
    printf("Br %.2f|", inputData.getBrakeRatio());
}

void VehicleDebuger::printEngineRpm(Vehicle& vehicle) {
    printf("RPM %i|", (int)vehicle.getEngine().getRpm());
}

void VehicleDebuger::printEngineTorque(Vehicle& vehicle) {
    printf("Trq %i|", (int)vehicle.getEngine().getTorque());
}

void VehicleDebuger::printWheelsAngularVelocity(Vehicle& vehicle) {
    printf("Wh %.2f %.2f %.2f %.2f|",
        vehicle.getWheel(0).getAngularVelocity(),
        vehicle.getWheel(1).getAngularVelocity(),
        vehicle.getWheel(2).getAngularVelocity(),
        vehicle.getWheel(3).getAngularVelocity());
}

void VehicleDebuger::printDiffBetweenRpmAndAngularVelocity(Vehicle& vehicle) {
    float diff = vehicle.getEngine().getRpm() - vehicle.getAverageDriveWheelsRpm() * vehicle.getGearbox().getCurrentGearRatio();
    printf("Df %i|", (int)diff);
}

void VehicleDebuger::printSlipRatio(Vehicle& vehicle, bool allWheels) {
    if (allWheels) {
        SlipRatio nonDriveWheelSlipRatio = vehicle.getNonDriveWheel(0).getSlipRatio();
        SlipRatio driveWheelSlipRatio = vehicle.getDriveWheel(0).getSlipRatio();
        printf("SR %.2f(%.2f %.2f) %.2f(%.2f %.2f)|",
            nonDriveWheelSlipRatio.value,
            nonDriveWheelSlipRatio.drivenVelocity,
            nonDriveWheelSlipRatio.linearVelocity,
            driveWheelSlipRatio.value,
            driveWheelSlipRatio.drivenVelocity,
            driveWheelSlipRatio.linearVelocity);
    } else {
        SlipRatio slipRatio = vehicle.getDriveWheel(0).getSlipRatio();
        printf("SR %.2f(%.2f %.2f)|", slipRatio.value, slipRatio.drivenVelocity, slipRatio.linearVelocity);
    }
}

void VehicleDebuger::printSlipAngle(Vehicle& vehicle) {
    printf("SA %.1f %.1f %.1f %.1f|",
        UnitConverter::radiansToDegrees(vehicle.getNonDriveWheel(0).getSlipAngle()),
        UnitConverter::radiansToDegrees(vehicle.getNonDriveWheel(1).getSlipAngle()),
        UnitConverter::radiansToDegrees(vehicle.getDriveWheel(0).getSlipAngle()),
        UnitConverter::radiansToDegrees(vehicle.getDriveWheel(1).getSlipAngle()));
}

void VehicleDebuger::printLongitudinalForce(Vehicle& vehicle) {
    Wheel& frontLeftWheel = vehicle.getWheel(WheelPosition::frontLeft);
    Wheel& frontRightWheel = vehicle.getWheel(WheelPosition::frontRight);
    Wheel& rearLeftWheel = vehicle.getWheel(WheelPosition::rearLeft);
    Wheel& rearRightWheel = vehicle.getWheel(WheelPosition::rearRight);
    printf("Lng ");
    printLongitudinalForce(frontLeftWheel);
    printLongitudinalForce(frontRightWheel);
    printLongitudinalForce(rearLeftWheel);
    printLongitudinalForce(rearRightWheel, true);
    printf("|");
}

void VehicleDebuger::printLongitudinalForce(Wheel& wheel, bool last) {
    if (wheel.getLongitudinalForce().getLength() == wheel.getLongitudinalForceBeforeNormalize()) {
        printf("%i",
            (int)(wheel.getLongitudinalForce().getLength() * Numeric::getSign(wheel.getSlipRatio().value)));
    } else {
        printf("%i(%i)",
            (int)(wheel.getLongitudinalForce().getLength() * Numeric::getSign(wheel.getSlipRatio().value)),
            (int)wheel.getLongitudinalForceBeforeNormalize());
    }
    if (!last) printf(" ");
}

void VehicleDebuger::printLateralForce(Vehicle& vehicle) {
    Wheel& frontLeftWheel = vehicle.getWheel(WheelPosition::frontLeft);
    Wheel& frontRightWheel = vehicle.getWheel(WheelPosition::frontRight);
    Wheel& rearLeftWheel = vehicle.getWheel(WheelPosition::rearLeft);
    Wheel& rearRightWheel = vehicle.getWheel(WheelPosition::rearRight);
    printf("Lat ");
    printLateralForce(frontLeftWheel);
    printLateralForce(frontRightWheel);
    printLateralForce(rearLeftWheel);
    printLateralForce(rearRightWheel, true);
    printf("|");
}

void VehicleDebuger::printLateralForce(Wheel& wheel, bool last) {
    if (wheel.getLateralForce().getLength() == wheel.getLateralForceBeforeNormalize()) {
        printf("%i", (int)(wheel.getLateralForce().getLength()));
    } else {
        printf("%i(%i)", (int)(wheel.getLateralForce().getLength()), (int)wheel.getLateralForceBeforeNormalize());
    }
    if (!last) printf(" ");
}

void VehicleDebuger::printVehicleLinearVelocity(Vehicle& vehicle) {
    Vector3 velocity = vehicle.getLinearVelocity();
    float v = UnitConverter::msToKmh(velocity.getLength() * Numeric::getSign(vehicle.getChassisFrontNormal().dotProduct(velocity)));
    printf("V %.2f|", v);
}

void VehicleDebuger::printVehicleAngularVelocity(Vehicle& vehicle) {
    float velocity = vehicle.getAngularVelocity().getLength();
    printf("AngV %.2f|", velocity);
}

void VehicleDebuger::printSpringForce(Vehicle& vehicle) {
    printf("Spring %i %i %i %i|",
        (int)vehicle.getSpring(0).getSpringForce(),
        (int)vehicle.getSpring(1).getSpringForce(),
        (int)vehicle.getSpring(2).getSpringForce(),
        (int)vehicle.getSpring(3).getSpringForce());
}

void VehicleDebuger::printSpringLengths(Vehicle& vehicle) {
    printf("SpringLn %.4f %.4f %.4f %.4f|",
        vehicle.getSpring(0).getLength(),
        vehicle.getSpring(1).getLength(),
        vehicle.getSpring(2).getLength(),
        vehicle.getSpring(3).getLength());
}

void VehicleDebuger::printSpringPositions(Vehicle& vehicle) {
    printf("SpringPos (");
    printVector(vehicle.getSpring(0).getPosition());
    printf(") (");
    printVector(vehicle.getSpring(1).getPosition());
    printf(") (");
    printVector(vehicle.getSpring(2).getPosition());
    printf(") (");
    printVector(vehicle.getSpring(3).getPosition());
    printf(")|");
}

void VehicleDebuger::printWheelsGroundContactPoint(Vehicle& vehicle) {
    printf("GroundPtn ");
    printVector(vehicle.getWheel(0).getGroundContactPoint());
    printf(" ");
    printVector(vehicle.getWheel(1).getGroundContactPoint());
    printf(" ");
    printVector(vehicle.getWheel(2).getGroundContactPoint());
    printf(" ");
    printVector(vehicle.getWheel(3).getGroundContactPoint());
    printf("|");
}

void VehicleDebuger::printWheelsGroundContactPointLength(Vehicle& vehicle) {
    printf("GroundPtnLngts %.3f %.3f %.3f %.3f|",
        vehicle.getWheel(0).getGroundContactPoint().getLength(),
        vehicle.getWheel(1).getGroundContactPoint().getLength(),
        vehicle.getWheel(2).getGroundContactPoint().getLength(),
        vehicle.getWheel(3).getGroundContactPoint().getLength());
}

void VehicleDebuger::printWheelsGroundContact(Vehicle& vehicle) {
    printf("HasGround %i %i %i %i|",
        vehicle.getWheel(0).hasGroundContact() ? 1 : 0,
        vehicle.getWheel(1).hasGroundContact() ? 1 : 0,
        vehicle.getWheel(2).hasGroundContact() ? 1 : 0,
        vehicle.getWheel(3).hasGroundContact() ? 1 : 0);
}

void VehicleDebuger::printWheelsSmokeRate(Vehicle& vehicle) {
    printf("Smoke %.2f %.2f %.2f %.2f|",
        vehicle.getWheel(0).getSmokeRate(),
        vehicle.getWheel(1).getSmokeRate(),
        vehicle.getWheel(2).getSmokeRate(),
        vehicle.getWheel(3).getSmokeRate());
}

void VehicleDebuger::printVector(Vector3 v) {
    printf("%.3f %.3f %.3f", v.x, v.y, v.z);
}

void VehicleDebuger::paintText(DrivingInputData& inputData) {
    const char* reset = "\033[0m";
    const char* green = "\033[1;32m";
    const char* red = "\033[1;31m";
    if (inputData.getThrottleRatio() > 0.0f) {
        std::cout << green;
    } else if (inputData.getBrakeRatio() > 0.0f) {
        std::cout << red;
    } else {
        std::cout << reset;
    }
}
