#pragma once

#include <common/Constants.h>
#include <lib/calc/Vector3.h>
#include <lib/system.h>
#include <model/common/common.h>
#include <model/vehicle/EngineTorqueCurve.h>
#include <model/vehicle/Gear.h>
#include <model/vehicle/PacejkaFormula.h>

class VehicleData : public Object {

    Array<PacejkaFormula, Constants::wheelsCount> _longitudinalForceCurve;
    Array<PacejkaFormula, Constants::wheelsCount> _lateralForceCurve;

public:
    float vehicleMass;

    /* engine */
    EngineTorqueCurve engineTorqueCurve;
    float engineMinRpm;
    float engineMaxRpm;
    float engineMaxReverseRpm;
    float engineBrakingTorque;
    float engineBrakingCoeff;

    /* gearbox */
    float gearboxEfficiency;
    float finalGearRatio;
    Array<float, Gear::_count> gearRatios;
    float autoUpShiftRpm;
    float autoDownShiftRpm;

    /* body */
    Measures bodyMeasures;
    Vector3 massCenter;
    float massCenterHeight;
    float maxVehicleCollisionLengthSquared;
    float bodyMaxPitch;
    float bodyMaxRoll;
    float airDragCoeff;
    float slipstreamActiveDistance;
    float slipstreamActiveDistanceSquared;
    float bodyBaseYawDamping;
    float bodyAirYawDamping;
    float airDensity;
    float rearWingLiftCoeff;
    float rearWingDragCoeff;
    float rearWingWidth;
    float rearWingLength;
    float rearWingArea;
    float rearWingDownForceCoeff;
    float rearWingDragForceCoeff;
    float barrierFrictionCoeff;

    /* lights */
    float frontLightsColorIntensity;
    Vector3 frontLightsColor;
    float rearLightsMaxDistance;
    float rearBrakeLightColorIntensity;
    Vector3 rearBrakeLightColor;
    float rearSideLightsColorIntensity;
    Vector3 rearSideLightsColor;

    /* chassis */
    float frontWheelLengthToMassCenter;
    float rearWheelLengthToMassCenter;
    float wheelbaseLength;
    float frontTrackWidth;
    float rearTrackWidth;

    /* wheel */
    float frontWheelRadius;
    float rearWheelRadius;
    float frontWheelWidth;
    float rearWheelWidth;
    float frontWheelSkidmarkWidth;
    float rearWheelSkidmarkWidth;
    float wheelTotalBrakingTorqueOneAxle;
    float frontBrakeBias;
    float rearBrakeBias;
    float maxSteeringAngle;
    float minRollingResistanceCoeff;
    float antiSpinCoeff;
    float wheelInertia;
    float tireStiffness;
    float tireDamping;
    float longitudinalForceLowVelocityLimit;
    float lateralForceLowVelocityLimit;
    float minSmokeRateSlipRatio;
    float maxSmokeRateSlipRatio;
    float smokeRateBlockedWheel;
    float minLinearVelocityForSmokeBlockedWheel;

    /* spring */
    float frontSpringStiffness;
    float frontSpringDamperCompression;
    float frontSpringDamperRebound;
    float frontSpringMinLength;
    float frontSpringMaxLength;
    float frontAntiRollStiffness;
    float rearSpringStiffness;
    float rearSpringDamperCompression;
    float rearSpringDamperRebound;
    float rearSpringMinLength;
    float rearSpringMaxLength;
    float rearAntiRollStiffness;

    float optimalSlipRatio;
    float optimalSlipRatioFrom;
    float optimalSlipRatioTo;

    VehicleData();
    //float getRollingResistanceCoeff(float linearVelocityNormalizedProjection);
    float getLongitudinalForceCoeff(int wheelIndex, float slipRatio);
    float getLateralForceCoeff(int wheelIndex, float slipAngle);
    float getLongitudinalForceMaxCoeff(int wheelIndex);
    float getLateralForceMaxCoeff(int wheelIndex);
    String getEngineStat(float rpmStep = 1000.0f);
};
