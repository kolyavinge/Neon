#include <engine/world/VehiclesCollisionLogic.h>
#include <lib/calc/Plane.h>
#include <lib/calc/TruncatedPlane.h>
#include <model/common/common.h>

Array<bool, CommonConstants::maxVehiclesCount> VehiclesCollisionLogic::resolveVehiclesCollision(Collection<Vehicle>& vehicles) {
    // ищим коллизии

    Array<bool, CommonConstants::maxVehiclesCount> anyVehicleCollisions;

    for (int i = 0; i < _collisionInfo.getCount(); i++) {
        _collisionInfo[i].collisionPoints.clear();
        _collisionInfo[i].collisionDepths.clear();
        _collisionInfo[i].anotherVehicleId.clear();
    }
    for (int i = 0; i < vehicles.getCount(); i++) {
        vehicles[i].getBody().getCollisionData().clearVehicleCollisions();
    }

    _calculatedBodyPlanesCache.fillZero();
    bool anyCollisionsFound = findVehiclesCollision(vehicles);
    if (!anyCollisionsFound) return anyVehicleCollisions;

    // устраняем коллизии

    // расчитываем новые скорости в точках соударения
    for (int i = 0; i < _collisionInfo.getCount(); i++) {
        Vehicle& vehicle = vehicles[i];
        CollisionInfo& collisionInfo = _collisionInfo[vehicle.getId()];
        if (collisionInfo.collisionPoints.getCount() == 0) continue;
        for (int j = 0; j < collisionInfo.collisionPoints.getCount(); j++) {
            Vehicle& anotherVehicle = vehicles[collisionInfo.anotherVehicleId[j]];
            vehicle.getBody().getCollisionData().addVehicleCollision(collisionInfo.collisionPoints[j], collisionInfo.collisionDepths[j].getLength());
            vehicle.calculateVelocitiesAfterCollisionToAnotherVehicle(
                collisionInfo.collisionPoints[j], collisionInfo.collisionDepths[j].getNormalized(), anotherVehicle);
        }
    }

    // вытаскиваем точки кузова из другой машины
    for (int i = 0; i < vehicles.getCount(); i++) {
        Vehicle& vehicle = vehicles[i];
        CollisionInfo& collisionInfo = _collisionInfo[vehicle.getId()];
        if (collisionInfo.collisionPoints.getCount() == 0) continue;
        Vector3 longestCollisionDepth = Vector3::getLongest(collisionInfo.collisionDepths);
        vehicle.moveByVector(longestCollisionDepth);
        anyVehicleCollisions[vehicle.getId()] = true;
    }

    return anyVehicleCollisions;
}

bool VehiclesCollisionLogic::findVehiclesCollision(Collection<Vehicle>& vehicles) {
    bool anyCollisionsFound = false;
    float maxVehicleCollisionLengthSquared = vehicles.first().getData().maxVehicleCollisionLengthSquared;
    for (int i = 0; i < vehicles.getCount() - 1; i++) {
        Vehicle& vehicleA = vehicles[i];
        for (int j = i + 1; j < vehicles.getCount(); j++) {
            Vehicle& vehicleB = vehicles[j];
            float lengthSquaredBetweenVehicles = vehicleA.getCenter().getLengthSquaredTo(vehicleB.getCenter());
            if (lengthSquaredBetweenVehicles > maxVehicleCollisionLengthSquared) continue;
            anyCollisionsFound |= findCollisionDepth(vehicleA, vehicleB) || findCollisionDepth(vehicleB, vehicleA);
        }
    }

    return anyCollisionsFound;
}

bool VehiclesCollisionLogic::findCollisionDepth(Vehicle& vehicleA, Vehicle& vehicleB) {
    // vehicleA - машинка которая ударилась в vehicleB
    // vehicleB - машинка в которую ударилась vehicleA
    Body& vehicleABody = vehicleA.getBody();
    Body& vehicleBBody = vehicleB.getBody();
    Vector3 vehicleACollisionPointFrom, vehicleACollisionPointTo;
    if (!findCollisionPoint(vehicleABody, vehicleBBody, output vehicleACollisionPointFrom, output vehicleACollisionPointTo)) return false;
    calculateBodyPlanesIfNeedFor(vehicleA);
    calculateBodyPlanesIfNeedFor(vehicleB);
    Collection<TruncatedPlane*>& vehicleBSidePlanes = vehicleBBody.getAllSidesTruncatedPlanes();
    for (int i = 0; i < vehicleBSidePlanes.getCount(); i++) {
        if (findCollisionDepthForBodySide(
            vehicleA.getId(), vehicleB.getId(), *vehicleBSidePlanes[i], vehicleACollisionPointFrom, vehicleACollisionPointTo)) {
            return true;
        }
    }

    // если точка пересечения точно лежит на стороне кузова, в findCollisionDepthForBodySide collisionDepth равен нулевому вектору
    // то в итоге считаем что пересечения нет, хотя findCollisionPoint выше показал что оно есть
    return false;
}

bool VehiclesCollisionLogic::findCollisionPoint(
    Body& vehicleABody, Body& vehicleBBody, output Vector3& vehicleACollisionPointFrom, output Vector3& vehicleACollisionPointTo) {

    // проверяем на соударение основные точки кузова
    Collection<Vector3>& vehicleABodyPoints = vehicleABody.getPoints();
    for (int pointIndex = 0; pointIndex < vehicleABodyPoints.getCount(); pointIndex++) {
        if (vehicleBBody.isPointInside(vehicleABodyPoints[pointIndex])) {
            vehicleACollisionPointTo = vehicleABodyPoints[pointIndex];
            vehicleACollisionPointFrom = vehicleABody.getOppositeDiagonalPointFor(pointIndex);
            return true;
        }
    }

    // если по ним не получилось найти соударение, то проверяем доп точки
    // делим каждую сторону кузова на отрезки помельче

    bool result = false;
    Vector3::divideByParts(vehicleABodyPoints[Box3dPoint::topUpLeft], vehicleABodyPoints[Box3dPoint::topUpRight], 4.0f, [&](Vector3 v) -> bool {
        if (vehicleBBody.isPointInside(v)) {
            vehicleACollisionPointTo = v;
            vehicleACollisionPointFrom = vehicleABody.getOppositeDiagonalPointFor(Box3dPoint::topUpLeft);
            result = true;
            return true;
        } else {
            return false;
        }
    });
    if (result) return true;

    Vector3::divideByParts(vehicleABodyPoints[Box3dPoint::topDownLeft], vehicleABodyPoints[Box3dPoint::topDownRight], 4.0f, [&](Vector3 v) -> bool {
        if (vehicleBBody.isPointInside(v)) {
            vehicleACollisionPointTo = v;
            vehicleACollisionPointFrom = vehicleABody.getOppositeDiagonalPointFor(Box3dPoint::topDownLeft);
            result = true;
            return true;
        } else {
            return false;
        }
    });
    if (result) return true;

    Vector3::divideByParts(vehicleABodyPoints[Box3dPoint::topDownLeft], vehicleABodyPoints[Box3dPoint::topUpLeft], 8.0f, [&](Vector3 v) -> bool {
        if (vehicleBBody.isPointInside(v)) {
            vehicleACollisionPointTo = v;
            vehicleACollisionPointFrom = vehicleABody.getOppositeDiagonalPointFor(Box3dPoint::topDownLeft);
            result = true;
            return true;
        } else {
            return false;
        }
    });
    if (result) return true;

    Vector3::divideByParts(vehicleABodyPoints[Box3dPoint::topDownRight], vehicleABodyPoints[Box3dPoint::topUpRight], 8.0f, [&](Vector3 v) -> bool {
        if (vehicleBBody.isPointInside(v)) {
            vehicleACollisionPointTo = v;
            vehicleACollisionPointFrom = vehicleABody.getOppositeDiagonalPointFor(Box3dPoint::topDownRight);
            result = true;
            return true;
        } else {
            return false;
        }
    });

    return result;
}

bool VehiclesCollisionLogic::findCollisionDepthForBodySide(int vehicleAId, int vehicleBId, Plane& vehicleBPlane, Vector3 rayFrom, Vector3 rayTo) {
    Vector3 _;
    if (!vehicleBPlane.hasCollision(rayFrom, rayTo, 0.01f, output _)) return false;
    Vector3 collisionPoint = vehicleBPlane.getProjectedPoint(rayTo);
    Vector3 collisionDepth = rayTo.getDirectionTo(collisionPoint);
    if (collisionDepth.isZero()) return false;
    CollisionInfo& collisionInfo = _collisionInfo[vehicleAId];
    collisionInfo.collisionPoints.add(collisionPoint);
    collisionInfo.collisionDepths.add(collisionDepth);
    collisionInfo.anotherVehicleId.add(vehicleBId);

    return true;
}

void VehiclesCollisionLogic::calculateBodyPlanesIfNeedFor(Vehicle& vehicle) {
    if (!_calculatedBodyPlanesCache[vehicle.getId()]) {
        vehicle.getBody().calculateTopTruncatedPlane();
        vehicle.getBody().calculateBottomTruncatedPlane();
        vehicle.getBody().calculateSideTruncatedPlanes();
        _calculatedBodyPlanesCache[vehicle.getId()] = true;
    }
}
