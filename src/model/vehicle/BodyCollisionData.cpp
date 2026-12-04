#include <model/vehicle/BodyCollisionData.h>

BodyCollision::BodyCollision() {
    _collisionDepth = 0.0f;
}

BodyCollision::BodyCollision(Vector3 collisionPoint, float collisionDepth) {
    _collisionPoint = collisionPoint;
    _collisionDepth = collisionDepth;
}

Vector3 BodyCollision::getForce() {
    return _force;
}

void BodyCollision::setForce(Vector3 force) {
    _force = force;
}

Vector3 BodyCollision::getCollisionPoint() {
    return _collisionPoint;
}

float BodyCollision::getCollisionDepth() {
    return _collisionDepth;
}

void BodyCollisionData::addPrimitiveCollision(Vector3 collisionPoint, float collisionDepth) {
    _primitiveCollisions.addByValue(BodyCollision(collisionPoint, collisionDepth));
}

void BodyCollisionData::addVehicleCollision(Vector3 collisionPoint, float collisionDepth) {
    _vehicleCollisions.addByValue(BodyCollision(collisionPoint, collisionDepth));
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
