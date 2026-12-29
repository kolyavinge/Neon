#include <lib/calc/Math.h>
#include <lib/calc/UnitConverter.h>
#include <lib/calc/Vector3.h>
#include <model/vehicle/VehicleData.h>
#include <model/vehicle/Wheel.h>

VehicleData::VehicleData() {
    vehicleMass = 1200.0f;

    /* engine */
    engineTorqueCurve.a = 500.0f; // max torque value
    engineTorqueCurve.b = 50.0f;
    engineTorqueCurve.c = 1.0f;
    engineTorqueCurve.d = 6000.0f;
    engineTorqueCurve.f = 3000.0f;
    engineMinRpm = 800.0f;
    engineMaxRpm = 8000.0f;
    engineMaxReverseRpm = 2500.0f;
    engineBrakingTorque = 20.0f; // если машинка плохо тормозит с отпущенным газом, можно прибавить это значение
    engineBrakingCoeff = 0.05f;

    /* gearbox */
    gearboxEfficiency = 0.9f;
    finalGearRatio = 3.5f;
    gearRatios[0] = finalGearRatio * -3.5f;
    gearRatios[1] = 0.0f;
    gearRatios[2] = finalGearRatio * 3.5f;
    gearRatios[3] = finalGearRatio * 2.5f;
    gearRatios[4] = finalGearRatio * 2.0f;
    gearRatios[5] = finalGearRatio * 1.8f;
    gearRatios[6] = finalGearRatio * 1.2f;
    gearRatios[7] = finalGearRatio * 0.8f;
    autoUpShiftRpm = engineMaxRpm - 1000.0f;
    autoDownShiftRpm = autoUpShiftRpm - 2000.0f;

    /* body */
    bodyMeasures.xLength = 1.6f;
    bodyMeasures.yLength = 3.5f;
    bodyMeasures.zLength = 0.7f;
    massCenter.set(0.0f, bodyMeasures.yLength / 2.0f, bodyMeasures.zLength / 2.0f);
    massCenterHeight = bodyMeasures.zLength / 2.0f;
    maxVehicleCollisionLengthSquared = Vector3(bodyMeasures.xLength, bodyMeasures.yLength, 0.0f).getLengthSquared();
    bodyMaxPitch = UnitConverter::degreesToRadians(10.0f);
    bodyMaxRoll = UnitConverter::degreesToRadians(15.0f);
    airDragCoeff = 0.2f;
    slipstreamActiveDistance = bodyMeasures.yLength + 0.5f;
    slipstreamActiveDistanceSquared = slipstreamActiveDistance * slipstreamActiveDistance;
    bodyBaseYawDamping = 500.0f; // сопротивление вращению на месте/низкой скорости
    bodyAirYawDamping = 10.0f;   // насколько сильнее воздух держит машину на скорости
    airDensity = 1.225f;
    rearWingLiftCoeff = 4.0f;
    rearWingDragCoeff = 1.0f;
    rearWingWidth = bodyMeasures.xLength;
    rearWingLength = 0.3f;
    rearWingArea = rearWingWidth * rearWingLength;
    rearWingDownForceCoeff = 0.5f * airDensity * rearWingArea * rearWingLiftCoeff;
    rearWingDragForceCoeff = 0.5f * airDensity * rearWingArea * rearWingDragCoeff;
    barrierFrictionCoeff = 20000.0f;

    /* lights */
    frontLightsColorIntensity = 25.0f;
    frontLightsColor.set(1.0f);
    frontLightsColor.setLength(frontLightsColorIntensity);
    rearLightsMaxDistance = 1.0f;
    rearBrakeLightColorIntensity = 50.0f;
    rearBrakeLightColor.set(1.0f, 0.0f, 0.0f);
    rearBrakeLightColor.setLength(rearBrakeLightColorIntensity);
    rearSideLightsColorIntensity = 10.0f;
    rearSideLightsColor.set(1.0f, 0.0f, 0.0f);
    rearSideLightsColor.setLength(rearSideLightsColorIntensity);

    /* chassis */
    wheelbaseLength = 2.0f;
    rearWheelLengthToMassCenter = 0.96f;
    frontWheelLengthToMassCenter = wheelbaseLength - rearWheelLengthToMassCenter;
    frontTrackWidth = bodyMeasures.xLength - 0.3f;
    rearTrackWidth = bodyMeasures.xLength - 0.25f;

    /* wheel */
    frontWheelRadius = 0.22f;
    rearWheelRadius = 0.26f;
    frontWheelWidth = 0.26f;
    rearWheelWidth = 0.37f;
    frontWheelSkidmarkWidth = 0.75f * frontWheelWidth;
    rearWheelSkidmarkWidth = 0.75f * rearWheelWidth;
    wheelTotalBrakingTorqueOneAxle = 3500.0f;
    frontBrakeBias = 0.6f;
    rearBrakeBias = 1.0f - frontBrakeBias;
    maxSteeringAngle = UnitConverter::degreesToRadians(30.0f);
    minRollingResistanceCoeff = 0.025f;
    antiSpinCoeff = 2000.0f;
    wheelInertia = 1.2f;
    tireStiffness = 50000.0f;
    tireDamping = 1500.0f;
    longitudinalForceLowVelocityLimit = 2.0f;
    lateralForceLowVelocityLimit = 4.0f;
    minSmokeRateSlipRatio = 2.0f;
    maxSmokeRateSlipRatio = 10.0f;
    smokeRateBlockedWheel = 0.8f;
    minLinearVelocityForSmokeBlockedWheel = UnitConverter::kmhToMs(5.0f);

    /* spring */
    const float stiffnessMul = 1000.0f;
    frontSpringStiffness = 50.0f * stiffnessMul;
    frontSpringDamperCompression = 2.5f * stiffnessMul;
    frontSpringDamperRebound = 3.0f * frontSpringDamperCompression;
    frontSpringMinLength = 0.15f;
    frontSpringMaxLength = 0.3f;
    frontAntiRollStiffness = 10000.0f;

    rearSpringStiffness = 50.0f * stiffnessMul;
    rearSpringDamperCompression = 2.5f * stiffnessMul;
    rearSpringDamperRebound = 3.0f * rearSpringDamperCompression;
    rearSpringMinLength = 0.15f;
    rearSpringMaxLength = 0.3f;
    rearAntiRollStiffness = 10000.0f;

    /* wheel longitudinal force */
    float D = 2.0f;
    PacejkaFormula longitudinalForceCurve(10.0f, 1.8f, D, 0.8f);
    _longitudinalForceCurve[(int)WheelPosition::frontLeft] = longitudinalForceCurve;
    _longitudinalForceCurve[(int)WheelPosition::frontRight] = longitudinalForceCurve;
    _longitudinalForceCurve[(int)WheelPosition::rearLeft] = longitudinalForceCurve;
    _longitudinalForceCurve[(int)WheelPosition::rearRight] = longitudinalForceCurve;

    /* wheel lateral force */
    float Dfront = 2.3f;
    float Drear = 1.0f;
    PacejkaFormula lateralForceCurveFront(0.714f, 1.4f, Dfront, -0.2f);
    PacejkaFormula lateralForceCurveRear(0.714f, 1.4f, Drear, -0.2f);
    _lateralForceCurve[(int)WheelPosition::frontLeft] = lateralForceCurveFront;
    _lateralForceCurve[(int)WheelPosition::frontRight] = lateralForceCurveFront;
    _lateralForceCurve[(int)WheelPosition::rearLeft] = lateralForceCurveRear;
    _lateralForceCurve[(int)WheelPosition::rearRight] = lateralForceCurveRear;

    optimalSlipRatio = Math::getArgumentForMaxValue(longitudinalForceCurve, 0.0f, 1.0f);
    optimalSlipRatioFrom = optimalSlipRatio - 0.05f;
    optimalSlipRatioTo = optimalSlipRatio + 0.05f;
}

//float VehicleData::getRollingResistanceCoeff(float linearVelocityNormalizedProjection) { TODO удалить
//    float friction = (1.0f - linearVelocityNormalizedProjection) * 500.0f;
//    return Math::max(friction, minRollingResistanceCoeff);
//}

float VehicleData::getLongitudinalForceCoeff(int wheelIndex, float slipRatio) {
    return _longitudinalForceCurve[wheelIndex].getValue(slipRatio);
}

float VehicleData::getLateralForceCoeff(int wheelIndex, float slipAngle) {
    slipAngle = UnitConverter::radiansToDegrees(slipAngle); // формула рассчитана на градусы
    return _lateralForceCurve[wheelIndex].getValue(slipAngle);
}

float VehicleData::getLongitudinalForceMaxCoeff(int wheelIndex) {
    return _longitudinalForceCurve[wheelIndex].getMaxValue();
}

float VehicleData::getLateralForceMaxCoeff(int wheelIndex) {
    return _lateralForceCurve[wheelIndex].getMaxValue();
}

String VehicleData::getEngineStat(float rpmStep) {
    String result;
    result.append(L"RPM:\t");
    for (float rpm = 1000.0f; rpm <= engineMaxRpm; rpm += rpmStep) {
        String rpmStr = Numeric::intToString((int)rpm);
        result.append(rpmStr);
        result.append(L"\t");
    }
    result.append(L"\r\nTorque:\t");
    for (float rpm = 1000; rpm <= engineMaxRpm; rpm += rpmStep) {
        int torque = (int)engineTorqueCurve.getValue(rpm);
        String torqueStr = Numeric::intToString(torque);
        result.append(torqueStr);
        result.append(L"\t");
    }

    return result;
}
