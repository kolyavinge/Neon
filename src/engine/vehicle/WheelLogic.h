#pragma once

#include <lib/calc/Vector3.h>
#include <lib/system.h>
#include <model/vehicle/Vehicle.h>
#include <model/vehicle/VehicleData.h>
#include <model/vehicle/Wheel.h>

class WheelLogic : public Object {

    VehicleData _data;

public:
    void calculateDriveWheelAngularVelocity(Wheel& wheel, float vehicleLinearVelocity, float engineTorque, float gearRatio, float springForce, float dt);
    void brakeByWheels(Vehicle& vehicle, float dt);
    void calculateWheelAngularVelocityByLinear(Vehicle& vehicle, float dt);
    void calculateWheelAngularVelocityWithoutGroundContact(Vehicle& vehicle, float dt);
    SlipRatio calculateSlipRatio(Wheel& wheel, Vector3 vehicleLinearVelocity, Vector3 chassisFrontNormal);
    float calculateSlipAngle(Wheel& wheel, Vector3 vehicleLinearVelocity);
    Vector3 calculateLongitudinalForce(Wheel& wheel, Vector3 vehicleLinearVelocity, Vector3 chassisFrontNormal, float springForce, float dt);
    Vector3 calculateLateralForce(Wheel& wheel, Vector3 vehicleLinearVelocity, float springForce);
    Vector3 calculateRollingResistanceForce(Wheel& wheel, float vehicleFrontLinearVelocity);
    Vector3 calculateSkiddingForce(Wheel& wheel, Vector3 vehicleLinearVelocity, float brakeRatio);
    Vector3 calculateAntiSpinTorque(Vector3 vehicleAngularVelocity);
    void normalizeLongitudinalAndLateralForces(inoutput Vector3& longitudinalForce, inoutput Vector3& lateralForce, float springForce, WheelPosition position);
    void updateFrontAndOutsideNormals(Vehicle& vehicle);
    void calculateNormalsBySteeringAngle(
        float steeringAngle,
        Vector3 chassisFrontNormal,
        Vector3 chassisUpNormal,
        output Vector3& newWheelFrontNormal,
        output Vector3& newLeftWheelOutsideNormal,
        output Vector3& newRightWheelOutsideNormal);
    void calculateWheelsSmokeAndSkidmarkRate(Vehicle& vehicle);

private:
    void brake(Wheel& wheel, float brakeRatio, float dt);
    void calculateWheelSmokeAndSkidmarkRate(Wheel& wheel, float vehicleLinearVelocity, float brakeRatio);
};
