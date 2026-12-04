#pragma once

#include <lib/calc/Vector3.h>
#include <lib/system.h>

class BodyCollision : public Object {

    Vector3 _force;
    Vector3 _collisionPoint;
    float _collisionDepth;

public:
    BodyCollision();
    BodyCollision(Vector3 collisionPoint, float collisionDepth);
    Vector3 getForce();
    void setForce(Vector3 force);
    Vector3 getCollisionPoint();
    float getCollisionDepth();
};

class BodyCollisionData : public Object {

    List<BodyCollision> _primitiveCollisions;
    List<BodyCollision> _vehicleCollisions;

public:
    void addPrimitiveCollision(Vector3 collisionPoint, float collisionDepth);
    void addVehicleCollision(Vector3 collisionPoint, float collisionDepth);
    Collection<BodyCollision>& getPrimitiveCollisions();
    Collection<BodyCollision>& getVehicleCollisions();
    void clearPrimitiveCollisions();
    void clearVehicleCollisions();
};
