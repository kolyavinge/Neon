#pragma once

#include <engine/vehicle/WheelLogic.h>
#include <lib/di/Resolver.h>
#include <lib/system.h>
#include <model/vehicle/Spring.h>
#include <model/vehicle/Vehicle.h>
#include <model/vehicle/Wheel.h>

class ForceLogic : public Object {

    WheelLogic& _wheelLogic;

public:
    static ForceLogic* resolve(Resolver& resolver) {
        return new ForceLogic(
            resolver.resolve<WheelLogic>());
    }

    ForceLogic(
        WheelLogic& wheelLogic);

    void calculateAndApplyForces(Vehicle& vehicle, Collection<Vehicle>& vehicles);

private:
    void applyForces(Vehicle& vehicle);
    void calculateSpringForces(Vehicle& vehicle);
    void calculateAntiRollForces(Vehicle& vehicle);
    void calculateAntiRollForces(Wheel& leftWheel, Wheel& rightWheel, Spring& leftSpring, Spring& rightSpring, float antiRollStiffness);
    void calculateWheelForces(Vehicle& vehicle);
    void adjustLongitudinalForces(Vehicle& vehicle);
    void calculateAirDragForces(Vehicle& vehicle, Collection<Vehicle>& vehicles);
    float getAirDragCoeff(Vehicle& vehicle, Collection<Vehicle>& vehicles);
    void calculateRearWingForces(Vehicle& vehicle);
    void calculateBodyCollisionForces(Vehicle& vehicle);
};
