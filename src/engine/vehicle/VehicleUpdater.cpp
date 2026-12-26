#include <common/Constants.h>
#include <engine/vehicle/VehicleUpdater.h>

VehicleUpdater::VehicleUpdater(
    EngineLogic& engineLogic,
    WheelLogic& wheelLogic,
    ForceLogic& forceLogic,
    GearboxLogic& gearboxLogic,
    SteeringLogic& steeringLogic,
    WheelGroundContactLogic& wheelGroundContactLogic,
    BarrierCollisionLogic& barrierCollisionLogic,
    VehiclesCollisionLogic& vehiclesCollisionLogic) :
    _engineLogic(engineLogic),
    _wheelLogic(wheelLogic),
    _forceLogic(forceLogic),
    _gearboxLogic(gearboxLogic),
    _steeringLogic(steeringLogic),
    _wheelGroundContactLogic(wheelGroundContactLogic),
    _barrierCollisionLogic(barrierCollisionLogic),
    _vehiclesCollisionLogic(vehiclesCollisionLogic) {
}

void VehicleUpdater::update(Collection<Vehicle>& vehicles, float dt) {
    Array<bool, Constants::maxVehiclesCount> anyBarrierCollisions;

    for (int i = 0; i < vehicles.getCount(); i++) {
        Vehicle& vehicle = vehicles[i];
        vehicle.updatePrevStateForAllWheels();
        if (vehicle.isFrozen()) continue;
        _steeringLogic.steer(vehicle);
        bool isShifted = _gearboxLogic.shift(vehicle);
        if (isShifted) {
            _engineLogic.synchEngineAndWheels(vehicle);
        }
        _engineLogic.applyEngineTorqueToWheels(vehicle, dt);
        _wheelLogic.brakeByWheels(vehicle, dt);
        _wheelLogic.calculateWheelAngularVelocityByLinear(vehicle, dt);
        _wheelLogic.calculateWheelAngularVelocityWithoutGroundContact(vehicle, dt);
        _forceLogic.calculateAndApplyForces(vehicle, vehicles, dt);
        vehicle.calculateBodyPosition();
        vehicle.calculatePositionForAllSprings();
        bool wheelsHaveNewGroundContacts = _wheelGroundContactLogic.resolveWheelGroundContacts(vehicle);
        if (wheelsHaveNewGroundContacts) {
            // рассчитываем новую позицию
            vehicle.calculateLengthForAllSprings();
            vehicle.calculateCenterVelocityForAllWheels();
            vehicle.calculateBodyPosition();
            _wheelLogic.updateFrontAndOutsideNormals(vehicle);
            _engineLogic.synchEngineAndWheels(vehicle);
        } else {
            // сбрасываем на предыдущую, машинка будет заморожена (frozen)
            vehicle.resetToPrevPosition();
            vehicle.calculatePositionForAllSprings();
            vehicle.clearAllVelocitiesAndForces();
        }
        vehicle.calculateModelMatrixForAllWheels();
        bool hasCollisions = _barrierCollisionLogic.resolveBarrierCollisions(vehicle);
        // после поиска соударений габаритные точки кузова будут скорректированы
        anyBarrierCollisions[vehicle.getId()] = hasCollisions;
    }

    Array<bool, Constants::maxVehiclesCount> anyVehicleCollisions = _vehiclesCollisionLogic.resolveVehiclesCollision(vehicles);
    // после поиска соударений габаритные точки кузова будут скорректированы

    for (int i = 0; i < vehicles.getCount(); i++) {
        Vehicle& vehicle = vehicles[i];
        bool anyCollisions = anyBarrierCollisions[vehicle.getId()] || anyVehicleCollisions[vehicle.getId()];
        if (anyCollisions) {
            vehicle.calculatePositionForAllSprings();
            _wheelGroundContactLogic.resolveWheelGroundContacts(vehicle);
            vehicle.calculateCenterVelocityForAllWheels();
            vehicle.calculateBodyPosition();
            _wheelLogic.updateFrontAndOutsideNormals(vehicle);
            vehicle.calculateModelMatrixForAllWheels();
        }
        _wheelLogic.calculateWheelsSmokeRate(vehicle);
        _wheelLogic.calculateWheelsSkidmarkRate(vehicle);
        vehicle.updateLights(dt);
    }
}
