#include <model/vehicle/BodyCollisionData.h>

BodyPrimitiveCollision::BodyPrimitiveCollision() {}

BodyPrimitiveCollision::BodyPrimitiveCollision(Vector3 applyPoint) {
    _applyPoint = applyPoint;
}

Vector3 BodyPrimitiveCollision::getForce() {
    return _force;
}

void BodyPrimitiveCollision::setForce(Vector3 force) {
    _force = force;
}

Vector3 BodyPrimitiveCollision::getApplyPoint() {
    return _applyPoint;
}

void BodyCollisionData::addPrimitiveCollision(Vector3 collisionPoint) {
    _primitiveCollisions.addByValue(BodyPrimitiveCollision(collisionPoint));
}

Collection<BodyPrimitiveCollision>& BodyCollisionData::getPrimitiveCollisions() {
    return _primitiveCollisions;
}

void BodyCollisionData::clearPrimitiveCollisions() {
    _primitiveCollisions.clear();
}
