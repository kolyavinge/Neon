#pragma once

#include <lib/calc/Vector3.h>
#include <lib/system.h>

class BodyCollision : public Object {

    Vector3 _force;
    Vector3 _applyPoint;

public:
    BodyCollision();
    BodyCollision(Vector3 applyPoint);
    Vector3 getForce();
    void setForce(Vector3 force);
    Vector3 getApplyPoint();
};

class BodyCollisionData : public Object {

    List<BodyCollision> _primitiveCollisions;
    List<BodyCollision> _vehicleCollisions;

public:
    void addPrimitiveCollision(Vector3 collisionPoint);
    void addVehicleCollision(Vector3 collisionPoint);
    Collection<BodyCollision>& getPrimitiveCollisions();
    Collection<BodyCollision>& getVehicleCollisions();
    void clearPrimitiveCollisions();
    void clearVehicleCollisions();
};
