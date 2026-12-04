#pragma once

#include <lib/calc/Vector3.h>
#include <lib/system.h>

class BodyPrimitiveCollision : public Object {

    Vector3 _force;
    Vector3 _applyPoint;

public:
    BodyPrimitiveCollision();
    BodyPrimitiveCollision(Vector3 applyPoint);
    Vector3 getForce();
    void setForce(Vector3 force);
    Vector3 getApplyPoint();
};

class BodyCollisionData : public Object {

    List<BodyPrimitiveCollision> _primitiveCollisions;

public:
    void addPrimitiveCollision(Vector3 collisionPoint);
    Collection<BodyPrimitiveCollision>& getPrimitiveCollisions();
    void clearPrimitiveCollisions();
};
