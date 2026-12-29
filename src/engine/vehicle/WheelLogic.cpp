#include <common/Constants.h>
#include <engine/vehicle/WheelLogic.h>
#include <lib/calc/Math.h>
#include <model/vehicle/Gearbox.h>
#include <model/vehicle/Spring.h>
#include <model/vehicle/Wheel.h>

void WheelLogic::calculateDriveWheelAngularVelocity(
    Wheel& wheel, float vehicleLinearVelocity, float engineTorque, float gearRatio, float springForce, float dt) {
    float driveTorque = engineTorque * gearRatio * _data.gearboxEfficiency / (float)Constants::oneAxleWheelsCount;
    float roadTorque = wheel.getLongitudinalForce().dotProduct(wheel.getFrontNormal()) * wheel.getRadius();
    float wheelTorque = driveTorque - roadTorque;
    float angularAcceleration = wheelTorque / _data.wheelInertia;
    float angularVelocity = wheel.getAngularVelocity();
    float sign = Numeric::getSign(angularVelocity);
    angularVelocity += angularAcceleration * dt;
    bool brakeByEngine = engineTorque < 0.0f;
    if (brakeByEngine) {
        float newSign = Numeric::getSign(angularVelocity);
        if (sign != newSign) {
            angularVelocity = 0.0f;
            wheel.setAccumulatedDeflection(0.0f);
        }
    }
    if (Numeric::floatEquals(angularVelocity, 0.0f, Constants::angularVelocityEps) &&
        Numeric::floatEquals(vehicleLinearVelocity, 0.0f, Constants::linearVelocityEps)) {
        // момент от двигателя слишком слаб, чтобы сорвать пружину зацепа
        float maxForceTorque = springForce * _data.getLongitudinalForceMaxCoeff((int)wheel.getPosition()) * wheel.getRadius();
        if (Math::abs(driveTorque) < Math::abs(maxForceTorque)) {
            angularVelocity = 0.0f;
            wheel.setAccumulatedDeflection(0.0f);
        }
    }
    wheel.setAngularVelocity(angularVelocity);
}

void WheelLogic::brakeByWheels(Vehicle& vehicle, float dt) {
    float brakeRatio = vehicle.getDrivingInputData().getBrakeRatio();
    if (brakeRatio > 0.0f) {
        for (int i = 0; i < Constants::wheelsCount; i++) {
            Wheel& wheel = vehicle.getWheel(i);
            brake(wheel, brakeRatio, dt);
        }
    }
}

void WheelLogic::brake(Wheel& wheel, float brakeRatio, float dt) {
    bool lockedByBrakes = !wheel.isSpinning() && brakeRatio > 0.0f;
    if (lockedByBrakes) return;
    float angularVelocity = wheel.getAngularVelocity();
    float sign = Numeric::getSign(angularVelocity);
    float brakingTorque = -sign * brakeRatio * wheel.getBrakeBias() * _data.wheelTotalBrakingTorqueOneAxle / Constants::oneAxleWheelsCount;
    float angularAcceleration = brakingTorque / _data.wheelInertia;
    angularVelocity += angularAcceleration * dt;
    float newSign = Numeric::getSign(angularVelocity);
    if (sign != newSign) { // значение angularVelocity прошло через 0
        angularVelocity = 0.0f;
    }
    wheel.setAngularVelocity(angularVelocity);
}

void WheelLogic::calculateWheelAngularVelocityByLinear(Vehicle& vehicle, float dt) {
    Gearbox& gearbox = vehicle.getGearbox();
    Vector3 vehicleLinearVelocity = vehicle.getLinearVelocity();
    Vector3 chassisFrontNormal = vehicle.getChassisFrontNormal();
    float vehicleFrontLinearVelocity = vehicleLinearVelocity.dotProduct(chassisFrontNormal);
    float brakeRatio = vehicle.getDrivingInputData().getBrakeRatio();
    for (int i = 0; i < Constants::wheelsCount; i++) {
        Wheel& wheel = vehicle.getWheel(i);
        if (wheel.isDrive()) {
            if (!gearbox.isEngineAndWheelsConnected() || wheel.gotGroundContactThisFrame()) {
                wheel.calculateAngularVelocityByLinear(vehicleFrontLinearVelocity, brakeRatio);
            }
        } else {
            wheel.calculateAngularVelocityByLinear(vehicleFrontLinearVelocity, brakeRatio);
        }
        wheel.updateRotateAngle(dt);
    }
}

void WheelLogic::calculateWheelAngularVelocityWithoutGroundContact(Vehicle& vehicle, float dt) {
    float throttleRatio = vehicle.getDrivingInputData().getThrottleRatio();
    for (int i = 0; i < Constants::wheelsCount; i++) {
        Wheel& wheel = vehicle.getWheel(i);
        if (wheel.hasGroundContact()) continue;
        if (wheel.isDrive() && throttleRatio == 0.0f || !wheel.isDrive()) {
            wheel.mulAngularVelocityBy(0.99f);
            wheel.updateRotateAngle(dt);
        }
    }
}

SlipRatio WheelLogic::calculateSlipRatio(Wheel& wheel, Vector3 vehicleLinearVelocity, Vector3 chassisFrontNormal) {
    // slip ratio (коэффициент скольжения) - соотношение угловой скорости колеса к линейной
    float drivenVelocity = wheel.getDrivenVelocity();
    float linearVelocity = vehicleLinearVelocity.dotProduct(chassisFrontNormal);
    if (Numeric::floatEquals(drivenVelocity, 0.0f, Constants::linearVelocityEps) &&
        Numeric::floatEquals(linearVelocity, 0.0f, Constants::linearVelocityEps)) {
        return SlipRatio(drivenVelocity, linearVelocity, 0.0f);
    }
    if (Numeric::floatEquals(linearVelocity, 0.0f)) linearVelocity = 1e-2f;
    float slipRatio = (drivenVelocity - linearVelocity) / Math::abs(linearVelocity);

    return SlipRatio(drivenVelocity, linearVelocity, slipRatio);
}

float WheelLogic::calculateSlipAngle(Wheel& wheel, Vector3 vehicleLinearVelocity) {
    // slip angle (угол увода) - угол между направлением, в которое повернуто колесо, и направлением его движения
    // знак lateralVelocity разный для левого и правого колеса
    // longitudinalVelocity всегда положительный, для slip angle не важно едет колесо вперед или назад
    float lateralVelocity = wheel.getOutsideNormal().dotProduct(vehicleLinearVelocity);
    float longitudinalVelocity = Math::abs(wheel.getFrontNormal().dotProduct(vehicleLinearVelocity));
    float slipAngle = -Math::arctan2(lateralVelocity, longitudinalVelocity);
    if (Numeric::floatEquals(slipAngle, 0.0f, Constants::slipAngleEps)) return 0.0f;

    return slipAngle;
}

Vector3 WheelLogic::calculateLongitudinalForce(Wheel& wheel, Vector3 vehicleLinearVelocity, Vector3 chassisFrontNormal, float springForce, float dt) {
    Vector3 longitudinalForce;
    if (wheel.isSpinning()) {
        // колесо вращается - силу ориентируем по нормали колеса
        longitudinalForce = wheel.getGroundPrimitive()->getProjectedVector(wheel.getFrontNormal());
    } else {
        // колесо заблокировано - силу ориентируем по скорости машины
        longitudinalForce = wheel.getGroundPrimitive()->getProjectedVector(vehicleLinearVelocity);
    }

    if (longitudinalForce.isZero()) return longitudinalForce;
    longitudinalForce.normalize();
    float maxForce = springForce * _data.getLongitudinalForceMaxCoeff((int)wheel.getPosition());

    // сила по модели упругой пружины (для низких скоростей)
    float drivenVelocity = wheel.getDrivenVelocity();
    float linearVelocity = vehicleLinearVelocity.dotProduct(chassisFrontNormal);
    float deltaV, accumulatedDeflection;
    if (Numeric::floatEquals(drivenVelocity, 0.0f, Constants::linearVelocityEps) &&
        Numeric::floatEquals(linearVelocity, 0.0f, Constants::linearVelocityEps)) {
        deltaV = 0.0f;
        accumulatedDeflection = 0.0f;
    } else {
        deltaV = drivenVelocity - linearVelocity;
        accumulatedDeflection = wheel.getAccumulatedDeflection() + deltaV * dt;
    }
    float slowVelocityForce = (_data.tireStiffness * accumulatedDeflection) + (_data.tireDamping * deltaV);
    if (Math::abs(slowVelocityForce) > maxForce) {
        slowVelocityForce = Numeric::getSign(slowVelocityForce) * maxForce;
        // корректируем деформацию, чтобы пружина не растягивалась бесконечно
        accumulatedDeflection = (slowVelocityForce - (_data.tireDamping * deltaV)) / _data.tireStiffness;
    }

    // сила по Пасейке (для высоких скоростей)
    float fastVelocityForce = springForce * _data.getLongitudinalForceCoeff((int)wheel.getPosition(), wheel.getSlipRatio().value);

    float blendFactor = Numeric::clamp(Math::abs(linearVelocity) / _data.longitudinalForceLowVelocityLimit, 0.0f, 1.0f);
    float resultForce = Math::lerp(slowVelocityForce, fastVelocityForce, blendFactor);
    if (blendFactor > 0.9f && maxForce > 0) {
        accumulatedDeflection = fastVelocityForce / _data.tireStiffness;
    }

    if (!wheel.isSpinning()) {
        // колесо заблокировано и скользит - сила всегда направлена против скорости
        Numeric::setNegativeSign(output resultForce);
    }
    longitudinalForce.mul(resultForce);
    wheel.setAccumulatedDeflection(accumulatedDeflection);

    return longitudinalForce;
}

Vector3 WheelLogic::calculateLateralForce(Wheel& wheel, Vector3 vehicleLinearVelocity, float springForce) {
    Vector3 lateralForce;
    if (!wheel.isSpinning()) {
        // если колесо заблокировано, то оно не может генерировать продольную силу
        // TODO попробовать сделать это через нормализацию
        return lateralForce;
    }
    lateralForce = wheel.getGroundPrimitive()->getProjectedVector(wheel.getOutsideNormal());
    if (lateralForce.isZero()) return lateralForce;
    lateralForce.normalize();
    float longitudinalVelocity = Math::abs(wheel.getFrontNormal().dotProduct(vehicleLinearVelocity));
    float velocityCoeff = Numeric::clamp(longitudinalVelocity / _data.lateralForceLowVelocityLimit, 0.0f, 1.0f);
    float lateralForceCoeff = _data.getLateralForceCoeff((int)wheel.getPosition(), wheel.getSlipAngle());
    float force = velocityCoeff * lateralForceCoeff * springForce;
    lateralForce.mul(force);

    return lateralForce;
}

Vector3 WheelLogic::calculateRollingResistanceForce(Wheel& wheel, float vehicleFrontLinearVelocity) {
    Vector3 rollingResistanceForce;
    if (Numeric::floatEquals(vehicleFrontLinearVelocity, 0.0f, Constants::linearVelocityEps)) return rollingResistanceForce;
    rollingResistanceForce = wheel.getGroundPrimitive()->getProjectedVector(wheel.getCenterVelocity());
    if (rollingResistanceForce.isZero()) return rollingResistanceForce;
    rollingResistanceForce.normalize();
    float force = -1.0f * _data.minRollingResistanceCoeff * _data.vehicleMass * Constants::gravityAccel;
    rollingResistanceForce.mul(force);

    return rollingResistanceForce;
}

Vector3 WheelLogic::calculateSkiddingForce(Wheel& wheel, Vector3 vehicleLinearVelocity) {
    Vector3 skiddingForce;
    float vehicleLinearVelocityLength = vehicleLinearVelocity.getLength();
    if (Numeric::floatEquals(vehicleLinearVelocityLength, 0.0f, Constants::linearVelocityEps)) return skiddingForce;
    float dotProduct = Math::abs(vehicleLinearVelocity.dotProduct(wheel.getOutsideRightNormal()) / vehicleLinearVelocityLength);
    if (dotProduct < 0.9f) return skiddingForce;
    skiddingForce = wheel.getGroundPrimitive()->getProjectedVector(wheel.getCenterVelocity());
    if (skiddingForce.isZero()) return skiddingForce;
    skiddingForce.normalize();
    float force = -1.0f * Math::max(_data.skiddingCoeff * dotProduct * vehicleLinearVelocityLength, _data.minSkiddingForce);
    skiddingForce.mul(force);

    return skiddingForce;
}

Vector3 WheelLogic::calculateAntiSpinTorque(Vector3 vehicleAngularVelocity) {
    Vector3 force = vehicleAngularVelocity;
    force.mul(-_data.antiSpinCoeff);

    return force;
}

void WheelLogic::normalizeLongitudinalAndLateralForces(
    inoutput Vector3& longitudinalForce, inoutput Vector3& lateralForce, float springForce, WheelPosition position) {
    // friction circle (Kamm's circle) круг сцепления (диаграмма Камма)
    // на самом деле это эллипс, тк максимальные значения продольной (longitudinal) и поперечной (lateral) сил не равны друг другу
    float curLater = lateralForce.getLength();
    float curLong = longitudinalForce.getLength();
    if (Numeric::floatEquals(curLater, 0.0f) || Numeric::floatEquals(curLong, 0.0f)) return;
    float maxLater = springForce * _data.getLateralForceMaxCoeff((int)position);
    float maxLong = springForce * _data.getLongitudinalForceMaxCoeff((int)position);
    float maxLater2 = maxLater * maxLater;
    float maxLong2 = maxLong * maxLong;
    // уравнение эллипса
    bool inFrictionCircle = ((curLater * curLater) / maxLater2) + ((curLong * curLong) / maxLong2) < 1.0f;
    if (inFrictionCircle) return;
    // находим любую точку пересечения прямой и эллипса (подробности в 'docs\friction circle.jpg')
    float k = curLong / curLater; // угловой коэфф прямой (вектора суммы сил)
    float n = (1.0f / maxLater2) + ((k * k) / maxLong2);
    float x = Math::sqrt(1.0f / n);
    float y = k * x;
    float normalizedLength = Math::sqrt(x * x + y * y);
    Vector3 sumForces(curLater, curLong, 0.0f);
    sumForces.setLength(normalizedLength);
    Assert::isFalse(Numeric::floatEquals(sumForces.x, 0.0f));
    Assert::isFalse(Numeric::floatEquals(sumForces.y, 0.0f));
    lateralForce.setLength(sumForces.x);
    longitudinalForce.setLength(sumForces.y);
}

void WheelLogic::updateFrontAndOutsideNormals(Vehicle& vehicle) {
    float steeringAngle = vehicle.getNonDriveWheel(0).getSteeringAngle(); // у обоих передних колес одинаковый угол поворота
    Vector3 chassisRightNormal = vehicle.getChassisRightNormal();
    Vector3 chassisFrontNormal = vehicle.getChassisFrontNormal();
    Vector3 chassisUpNormal = vehicle.getChassisUpNormal();
    Vector3 chassisLeftNormal = chassisRightNormal;
    chassisLeftNormal.mul(-1.0f);

    Vector3 nonDriveWheelFrontNormal, leftNonDriveWheelOutsideNormal, rightNonDriveWheelOutsideNormal;
    calculateNormalsBySteeringAngle(
        steeringAngle, chassisFrontNormal, chassisUpNormal,
        output nonDriveWheelFrontNormal, output leftNonDriveWheelOutsideNormal, output rightNonDriveWheelOutsideNormal);

    Wheel& frontLeftWheel = vehicle.getWheel(WheelPosition::frontLeft);
    Wheel& frontRightWheel = vehicle.getWheel(WheelPosition::frontRight);
    Wheel& rearLeftWheel = vehicle.getWheel(WheelPosition::rearLeft);
    Wheel& rearRightWheel = vehicle.getWheel(WheelPosition::rearRight);

    frontLeftWheel.setFrontNormal(nonDriveWheelFrontNormal);
    frontRightWheel.setFrontNormal(nonDriveWheelFrontNormal);
    rearLeftWheel.setFrontNormal(chassisFrontNormal);
    rearRightWheel.setFrontNormal(chassisFrontNormal);

    frontLeftWheel.setOutsideNormal(leftNonDriveWheelOutsideNormal);
    frontRightWheel.setOutsideNormal(rightNonDriveWheelOutsideNormal);
    rearLeftWheel.setOutsideNormal(chassisLeftNormal);
    rearRightWheel.setOutsideNormal(chassisRightNormal);
}

void WheelLogic::calculateNormalsBySteeringAngle(
    float steeringAngle,
    Vector3 chassisFrontNormal,
    Vector3 chassisUpNormal,
    output Vector3& newWheelFrontNormal,
    output Vector3& newLeftWheelOutsideNormal,
    output Vector3& newRightWheelOutsideNormal) {
    newWheelFrontNormal = Math::rotatePoint(chassisFrontNormal, steeringAngle, chassisUpNormal, Constants::axisOrigin);
    newWheelFrontNormal.normalize();

    newLeftWheelOutsideNormal = Math::rotatePoint(chassisFrontNormal, steeringAngle + Math::piHalf, chassisUpNormal, Constants::axisOrigin);
    newLeftWheelOutsideNormal.normalize();

    newRightWheelOutsideNormal = newLeftWheelOutsideNormal;
    newRightWheelOutsideNormal.mul(-1.0f);
}

void WheelLogic::calculateWheelsSmokeAndSkidmarkRate(Vehicle& vehicle) {
    float vehicleLinearVelocity = vehicle.getLinearVelocity().getLength();
    float brakeRatio = vehicle.getDrivingInputData().getBrakeRatio();
    for (int wheelIndex = 0; wheelIndex < Constants::wheelsCount; wheelIndex++) {
        Wheel& wheel = vehicle.getWheel(wheelIndex);
        wheel.setSmokeRate(0.0f);
        wheel.setSkidmarkRate(0.0f);
        if (wheel.hasGroundContact()) {
            calculateWheelSmokeAndSkidmarkRate(wheel, vehicleLinearVelocity, brakeRatio);
        }
    }
}

void WheelLogic::calculateWheelSmokeAndSkidmarkRate(Wheel& wheel, float vehicleLinearVelocity, float brakeRatio) {
    float smokeRate = 0.0f;
    float skidmarkRate = 0.0f;

    if (wheel.isSpinning() && wheel.getAngularVelocity() > 2.0f * Math::pi) {
        const float min = _data.minSmokeRateSlipRatio;
        const float max = _data.maxSmokeRateSlipRatio;
        smokeRate = (wheel.getSlipRatio().value - min) / (max - min);
        smokeRate = Numeric::clamp(smokeRate, 0.0f, 1.0f);
    } else if (brakeRatio > 0.0f && Math::abs(vehicleLinearVelocity) > _data.minLinearVelocityForSmokeBlockedWheel) {
        smokeRate = _data.smokeRateBlockedWheel; // blocked by brakes
    }

    if (smokeRate < 1.0f) {
        Vector3 projCenterVelocity = wheel.getGroundPrimitive()->getProjectedVector(wheel.getCenterVelocity());
        float projCenterVelocityLength = projCenterVelocity.getLength();
        if (!Numeric::floatEquals(projCenterVelocityLength, 0.0f, Constants::linearVelocityEps)) {
            float dotProduct = projCenterVelocity.dotProduct(wheel.getFrontNormal()) / projCenterVelocityLength;
            if (dotProduct < 0.85f) {
                float skidRate = (1.0f - Math::abs(dotProduct)) * Numeric::clamp(projCenterVelocityLength, 0.0f, 1.0f);
                smokeRate += skidRate;
            }
        }
    }

    smokeRate = Numeric::clamp(smokeRate, 0.0f, 1.0f);
    skidmarkRate = smokeRate;
    if (skidmarkRate < 0.05f) skidmarkRate = 0.0f;

    wheel.setSmokeRate(smokeRate);
    wheel.setSkidmarkRate(skidmarkRate);
}
