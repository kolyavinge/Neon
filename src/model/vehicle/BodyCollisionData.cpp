#include <model/vehicle/BodyCollisionData.h>

BodyCollision::BodyCollision() {}

BodyCollision::BodyCollision(Vector3 applyPoint) {
    _applyPoint = applyPoint;
}

Vector3 BodyCollision::getForce() {
    return _force;
}

void BodyCollision::setForce(Vector3 force) {
    _force = force;
}

Vector3 BodyCollision::getApplyPoint() {
    return _applyPoint;
}

void BodyCollisionData::addPrimitiveCollision(Vector3 collisionPoint) {
    _primitiveCollisions.addByValue(BodyCollision(collisionPoint));
}

void BodyCollisionData::addVehicleCollision(Vector3 collisionPoint) {
    _vehicleCollisions.addByValue(BodyCollision(collisionPoint));
}

Collection<BodyCollision>& BodyCollisionData::getPrimitiveCollisions() {
    return _primitiveCollisions;
}

Collection<BodyCollision>& BodyCollisionData::getVehicleCollisions() {
    return _vehicleCollisions;
}

void BodyCollisionData::clearPrimitiveCollisions() {
    _primitiveCollisions.clear();
}

void BodyCollisionData::clearVehicleCollisions() {
    _vehicleCollisions.clear();
}
