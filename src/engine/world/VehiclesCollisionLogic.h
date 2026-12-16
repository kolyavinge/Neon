#pragma once

#include <common/constants.h>
#include <lib/calc/Plane.h>
#include <lib/calc/Vector3.h>
#include <lib/system.h>
#include <model/vehicle/Body.h>
#include <model/vehicle/Vehicle.h>

class VehiclesCollisionLogic : public Object {

    class CollisionInfo : public Object {

    public:
        List<Vector3> collisionPoints;
        List<Vector3> collisionDepths;
        List<int> anotherVehicleId;
    };

    Array<CollisionInfo, CommonConstants::maxVehiclesCount> _collisionInfo;
    Array<bool, CommonConstants::maxVehiclesCount> _calculatedBodyPlanesCache;

public:
    Array<bool, CommonConstants::maxVehiclesCount> resolveVehiclesCollision(Collection<Vehicle>& vehicles);

private:
    bool findVehiclesCollision(Collection<Vehicle>& vehicles);
    bool findCollisionDepth(Vehicle& vehicleA, Vehicle& vehicleB);
    bool findCollisionPoint(Body& vehicleABody, Body& vehicleBBody, output Vector3& vehicleACollisionPointFrom, output Vector3& vehicleACollisionPointTo);
    bool findCollisionDepthForBodySide(int vehicleAId, int vehicleBId, Plane& vehicleBPlane, Vector3 rayFrom, Vector3 rayTo);
    void calculateBodyPlanesIfNeedFor(Vehicle& vehicle);
};
