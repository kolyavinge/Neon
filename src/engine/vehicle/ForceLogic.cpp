#include <common/Constants.h>
#include <engine/vehicle/ForceLogic.h>
#include <lib/calc/Math.h>
#include <lib/calc/Vector3.h>
#include <model/vehicle/Body.h>
#include <model/vehicle/BodyCollisionData.h>
#include <model/vehicle/Spring.h>
#include <model/vehicle/Wheel.h>

ForceLogic::ForceLogic(
    WheelLogic& wheelLogic) :
    _wheelLogic(wheelLogic) {
}

void ForceLogic::calculateAndApplyForces(Vehicle& vehicle, Collection<Vehicle>& vehicles, float dt) {
    calculateSpringForces(vehicle, dt);
    calculateAntiRollForces(vehicle);
    calculateWheelForces(vehicle, dt);
    adjustLongitudinalForces(vehicle, dt);
    calculateAirDragForces(vehicle, vehicles);
    calculateRearWingForces(vehicle);
    calculateBodyCollisionForces(vehicle);
    applyForces(vehicle, dt);
}

void ForceLogic::applyForces(Vehicle& vehicle, float dt) {
    // применяем силы которые действуют на машинку при движении
    Body& body = vehicle.getBody();
    Vector3 chassisUpNormal = vehicle.getChassisUpNormal();
    // силы от колес
    for (int wheelIndex = 0; wheelIndex < Constants::wheelsCount; wheelIndex++) {
        Wheel& wheel = vehicle.getWheel(wheelIndex);
        if (!wheel.hasGroundContact()) continue;
        Vector3 applyPoint = wheel.getGroundContactPoint();
        applyPoint.addMultiplied(vehicle.getChassisUpNormal(), 0.1f); // чуть выше земли, чтоб сильно не кренилась
        vehicle.applyForceAtPoint(wheel.getLongitudinalForce(), applyPoint);
        vehicle.applyForceAtPoint(wheel.getLateralForce(), applyPoint);
        vehicle.applyForceAtPoint(wheel.getRollingResistanceForce(), applyPoint);
        vehicle.applyForceAtPoint(wheel.getSkiddingForce(), applyPoint);
        vehicle.applyTorque(wheel.getAntiSpinTorque()); // TODO попробовать сделать через линейную силу, а не через крутящий момент
    }
    // силы от подвески
    for (int wheelIndex = 0; wheelIndex < Constants::wheelsCount; wheelIndex++) {
        Wheel& wheel = vehicle.getWheel(wheelIndex);
        if (!wheel.hasGroundContact()) continue;
        Spring& spring = vehicle.getSpring(wheelIndex);
        Vector3 applyPoint = wheel.getGroundContactPoint();
        Vector3 springForce = chassisUpNormal;
        springForce.mul(spring.getSpringForce());
        vehicle.applyForceAtPoint(springForce, applyPoint);
    }
    // силы после соударений о препядствия
    Collection<BodyCollision>& bodyPrimitiveCollisions = body.getCollisionData().getPrimitiveCollisions();
    for (int i = 0; i < bodyPrimitiveCollisions.getCount(); i++) {
        BodyCollision& collision = bodyPrimitiveCollisions[i];
        vehicle.applyForceAtPoint(collision.getForce(), collision.getCollisionPoint());
    }
    // силы после соударений о другие машинки
    Collection<BodyCollision>& bodyVehicleCollisions = body.getCollisionData().getVehicleCollisions();
    for (int i = 0; i < bodyVehicleCollisions.getCount(); i++) {
        BodyCollision& collision = bodyVehicleCollisions[i];
        vehicle.applyForceAtPoint(collision.getForce(), collision.getCollisionPoint());
    }
    vehicle.applyForceAtCenter(body.getAirDragForce());
    vehicle.applyTorque(body.getAirDragTorque());
    if (vehicle.getDriveWheel(0).hasGroundContact() && vehicle.getDriveWheel(1).hasGroundContact()) {
        vehicle.applyForceAtPoint(body.getRearWingDownForce(), body.getRearWingPosition());
    }
    vehicle.applyForceAtCenter(body.getRearWingDragForce());
    vehicle.applyGravity();
    vehicle.updatePosition(dt);
}

void ForceLogic::calculateSpringForces(Vehicle& vehicle, float dt) {
    for (int wheelIndex = 0; wheelIndex < Constants::wheelsCount; wheelIndex++) {
        Spring& spring = vehicle.getSpring(wheelIndex);
        spring.calculateSpringForce(dt);
    }
}

void ForceLogic::calculateAntiRollForces(Vehicle& vehicle) {
    // front wheels
    calculateAntiRollForces(
        vehicle.getWheel(WheelPosition::frontLeft), vehicle.getWheel(WheelPosition::frontRight),
        vehicle.getSpring(WheelPosition::frontLeft), vehicle.getSpring(WheelPosition::frontRight),
        vehicle.getData().frontAntiRollStiffness);
    // rear wheels
    calculateAntiRollForces(
        vehicle.getWheel(WheelPosition::rearLeft), vehicle.getWheel(WheelPosition::rearRight),
        vehicle.getSpring(WheelPosition::rearLeft), vehicle.getSpring(WheelPosition::rearRight),
        vehicle.getData().rearAntiRollStiffness);
}

void ForceLogic::calculateAntiRollForces(Wheel& leftWheel, Wheel& rightWheel, Spring& leftSpring, Spring& rightSpring, float antiRollStiffness) {
    float travelLeft = leftWheel.hasGroundContact() ? (leftSpring.getMaxLength() - leftSpring.getLength()) : 0.0f;
    float travelRight = rightWheel.hasGroundContact() ? (rightSpring.getMaxLength() - rightSpring.getLength()) : 0.0f;
    float antiRollForce = (travelLeft - travelRight) * antiRollStiffness;
    if (leftWheel.hasGroundContact()) {
        leftSpring.setAntiRollForce(-antiRollForce);
    } else {
        leftSpring.setAntiRollForce(0.0f);
    }
    if (rightWheel.hasGroundContact()) {
        rightSpring.setAntiRollForce(antiRollForce);
    } else {
        rightSpring.setAntiRollForce(0.0f);
    }
}

void ForceLogic::calculateWheelForces(Vehicle& vehicle, float dt) {
    Vector3 vehicleLinearVelocity = vehicle.getLinearVelocity();
    Vector3 chassisFrontNormal = vehicle.getChassisFrontNormal();
    float vehicleFrontLinearVelocity = vehicleLinearVelocity.dotProduct(chassisFrontNormal);
    float brakeRatio = vehicle.getDrivingInputData().getBrakeRatio();
    for (int wheelIndex = 0; wheelIndex < Constants::wheelsCount; wheelIndex++) {
        Wheel& wheel = vehicle.getWheel(wheelIndex);
        wheel.clearAllForces();
        if (!wheel.hasGroundContact()) continue;
        Spring& spring = vehicle.getSpring(wheelIndex);
        float springForce = spring.getSpringForce();
        SlipRatio slipRatio = _wheelLogic.calculateSlipRatio(wheel, vehicleLinearVelocity, chassisFrontNormal);
        float slipAngle = _wheelLogic.calculateSlipAngle(wheel, vehicleLinearVelocity);
        wheel.setSlipRatio(slipRatio);
        wheel.setSlipAngle(slipAngle);
        Vector3 longitudinalForce = _wheelLogic.calculateLongitudinalForce(wheel, vehicleLinearVelocity, chassisFrontNormal, springForce, dt);
        Vector3 lateralForce = _wheelLogic.calculateLateralForce(wheel, vehicleLinearVelocity, springForce);
        Vector3 rollingResistanceForce = _wheelLogic.calculateRollingResistanceForce(wheel, vehicleFrontLinearVelocity);
        Vector3 skiddingForce = _wheelLogic.calculateSkiddingForce(wheel, vehicleLinearVelocity, brakeRatio);
        Vector3 antiSpinTorque = _wheelLogic.calculateAntiSpinTorque(vehicle.getAngularVelocity());
        float longitudinalForceBeforeNormalize = longitudinalForce.getLength();
        float lateralForceBeforeNormalize = lateralForce.getLength();
        _wheelLogic.normalizeLongitudinalAndLateralForces(longitudinalForce, lateralForce, springForce, wheel.getPosition());
        wheel.setForces(
            longitudinalForce, lateralForce, rollingResistanceForce, skiddingForce, antiSpinTorque, longitudinalForceBeforeNormalize, lateralForceBeforeNormalize);
    }
}

void ForceLogic::adjustLongitudinalForces(Vehicle& vehicle, float dt) {
    // при торможении суммарная продольная сила может превысеть линейную скорость и развернуть ее в обратном направлении
    // чтобы этого избежать, пропорционально уменьшаем продольную силу каждого колеса
    if (!vehicle.isBrakingByWheelsOrEngine()) return;
    Vector3 vehicleLinearVelocity = vehicle.getLinearVelocity();
    Vector3 chassisFrontNormal = vehicle.getChassisFrontNormal();
    float vehicleFrontLinearVelocity = Math::abs(vehicleLinearVelocity.dotProduct(chassisFrontNormal));
    Vector3 longitudinalForceSum;
    for (int wheelIndex = 0; wheelIndex < Constants::wheelsCount; wheelIndex++) {
        longitudinalForceSum.add(vehicle.getWheel(wheelIndex).getLongitudinalForce());
    }
    if (longitudinalForceSum.isZero()) return;
    Vector3 longitudinalVelocity = longitudinalForceSum;
    longitudinalVelocity.div(vehicle.getData().vehicleMass);
    longitudinalVelocity.mul(dt);
    float longitudinalVelocityLength = longitudinalVelocity.getLength();
    if (longitudinalVelocityLength > vehicleFrontLinearVelocity) {
        float adjCoeff = vehicleFrontLinearVelocity / longitudinalVelocityLength / Constants::wheelsCount;
        for (int wheelIndex = 0; wheelIndex < Constants::wheelsCount; wheelIndex++) {
            vehicle.getWheel(wheelIndex).mulLongitudinalForceBy(adjCoeff);
        }
    }
}

void ForceLogic::calculateAirDragForces(Vehicle& vehicle, Collection<Vehicle>& vehicles) {
    Body& body = vehicle.getBody();
    Vector3 vehicleLinearVelocity = vehicle.getLinearVelocity();
    Vector3 vehicleAngularVelocity = vehicle.getAngularVelocity();
    Vector3 chassisFrontNormal = vehicle.getChassisFrontNormal();
    Vector3 chassisUpNormal = vehicle.getChassisUpNormal();
    float airDragCoeff = getAirDragCoeff(vehicle, vehicles);
    body.calculateAirDragForce(vehicleLinearVelocity, airDragCoeff);
    body.calculateAirDragTorque(vehicleLinearVelocity, vehicleAngularVelocity, chassisFrontNormal, chassisUpNormal);
}

float ForceLogic::getAirDragCoeff(Vehicle& vehicle, Collection<Vehicle>& vehicles) {
    VehicleData& data = vehicle.getData();
    for (int i = 0; i < vehicles.getCount(); i++) {
        Vehicle& otherVehicle = vehicles[i];
        if (vehicle.getId() == otherVehicle.getId()) continue;
        // check for slipstream
        Vector3 directionBetweenCenters = vehicle.getCenter().getDirectionTo(otherVehicle.getCenter());
        float lengthSquaredToCenter = directionBetweenCenters.getLengthSquared();
        if (lengthSquaredToCenter > data.slipstreamActiveDistanceSquared) continue;
        float lengthToCenter = Math::sqrt(lengthSquaredToCenter);
        float dotProductBetweenCenters = vehicle.getChassisFrontNormal().dotProduct(directionBetweenCenters) / lengthToCenter;
        bool isCollinear = Numeric::floatEquals(dotProductBetweenCenters, 1.0f, 0.1f);
        if (!isCollinear) continue;

        return 0.0f; // no air drag, active slipstream
    }

    return data.airDragCoeff;
}

void ForceLogic::calculateRearWingForces(Vehicle& vehicle) {
    Body& body = vehicle.getBody();
    Vector3 vehicleLinearVelocity = vehicle.getLinearVelocity();
    Vector3 chassisFrontNormal = vehicle.getChassisFrontNormal();
    body.calculateRearWingDownForce(vehicleLinearVelocity, chassisFrontNormal);
    body.calculateRearWingDragForce(vehicleLinearVelocity, chassisFrontNormal);
}

void ForceLogic::calculateBodyCollisionForces(Vehicle& vehicle) {
    Body& body = vehicle.getBody();
    bool hasAnyForces = body.calculateCollisionForces();
    if (hasAnyForces &&
        Numeric::floatEquals(vehicle.getLinearVelocity().getLength(), 0.0f, Constants::linearVelocityEps) &&
        Numeric::floatEquals(vehicle.getAngularVelocity().getLength(), 0.0f, Constants::angularVelocityEps)) {
        vehicle.clearAllVelocitiesAndForces();
    }
}
