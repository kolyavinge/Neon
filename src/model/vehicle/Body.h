#pragma once

#include <lib/calc/TruncatedPlane.h>
#include <lib/calc/Vector3.h>
#include <lib/system.h>
#include <model/common/RigidBody.h>
#include <model/common/common.h>
#include <model/vehicle/BodyCollisionData.h>
#include <model/vehicle/VehicleData.h>

class Body : public Object {

    VehicleData _data;
    Vector3 _airDragForce;
    Vector3 _airDragTorque;
    Vector3 _rearWingDownForce;
    Vector3 _rearWingDragForce;
    Box3d _box;
    TruncatedPlane _topTruncatedPlane;
    TruncatedPlane _bottomTruncatedPlane;
    Array<TruncatedPlane, 4> _sideTruncatedPlanes;
    Array<TruncatedPlane*, 6> _allSidesTruncatedPlanes;
    BodyCollisionData _collisionData;
    RigidBody& _rigidBody;

public:
    Body(RigidBody& rigidBody);
    void init();
    VehicleData& getData();
    Collection<Vector3>& getPoints();
    Vector3 getOppositeDiagonalPointFor(int pointIndex);
    Vector3 getAirDragForce();
    Vector3 getAirDragTorque();
    Vector3 getRearWingDownForce();
    Vector3 getRearWingDragForce();
    Vector3 getRearWingPosition();
    Vector3 getVelocityAtPoint(Vector3 bodyPoint);
    TruncatedPlane& getTopTruncatedPlane();
    TruncatedPlane& getBottomTruncatedPlane();
    Collection<TruncatedPlane>& getSideTruncatedPlanes();
    Collection<TruncatedPlane*>& getAllSidesTruncatedPlanes();
    BodyCollisionData& getCollisionData();
    void calculateAirDragForce(Vector3 vehicleLinearVelocity, float airDragCoeff);
    void calculateAirDragTorque(Vector3 vehicleLinearVelocity, Vector3 vehicleAngularVelocity, Vector3 chassisFrontNormal, Vector3 chassisUpNormal);
    void calculateRearWingDownForce(Vector3 vehicleLinearVelocity, Vector3 chassisFrontNormal);
    void calculateRearWingDragForce(Vector3 vehicleLinearVelocity, Vector3 chassisFrontNormal);
    bool calculateCollisionForces();
    void calculateBox(Vector3 vehicleCenter, Vector3 chassisRightNormal, Vector3 chassisFrontNormal, Vector3 chassisUpNormal);
    void calculateTopTruncatedPlane();
    void calculateBottomTruncatedPlane();
    void calculateSideTruncatedPlanes();
    bool isPointInside(Vector3 point);
};
