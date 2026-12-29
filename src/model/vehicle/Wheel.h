#pragma once

#include <lib/calc/TransformMatrix4.h>
#include <lib/calc/Vector3.h>
#include <lib/system.h>
#include <model/vehicle/VehicleData.h>
#include <model/world/WorldPrimitive.h>

enum class WheelPosition {
    frontLeft = 0,
    frontRight = 1,
    rearLeft = 2,
    rearRight = 3
};

class SlipRatio : public Object {

public:
    float drivenVelocity;
    float linearVelocity;
    float value;

    SlipRatio();
    SlipRatio(float driven, float linear, float slipRatio);
};

class WheelState : public Object {

public:
    Vector3 outsideRightNormal;
    bool hasGroundContact;
    Vector3 groundContactPoint;
    float skidmarkRate;

    WheelState();
    void init();
};

class Wheel : public Object {

    VehicleData _data;
    WheelPosition _position;
    float _radius;
    float _width;
    float _skidmarkWidth;
    float _brakeBias;
    float _rotateAngle;
    float _steeringAngle;
    float _angularVelocity;
    Vector3 _frontNormal;
    Vector3 _outsideNormal;
    Vector3 _center;
    Vector3 _centerVelocity;
    Vector3 _longitudinalForce;
    Vector3 _lateralForce;
    Vector3 _rollingResistanceForce;
    Vector3 _skiddingForce;
    Vector3 _antiSpinTorque;
    float _longitudinalForceBeforeNormalize;
    float _lateralForceBeforeNormalize;
    float _smokeRate;
    float _skidmarkRate;
    float _accumulatedDeflection;
    SlipRatio _slipRatio;
    float _slipAngle;
    bool _hasGroundContact;
    bool _gotGroundContactThisFrame;
    Vector3 _groundContactPoint;
    WorldPrimitive* _groundPrimitive;
    TransformMatrix4 _modelMatrix;
    WheelState _prevState;

public:
    Wheel();
    void init(WheelPosition position);
    WheelPosition getPosition();
    bool isDrive();
    float getRadius();
    float getWidth();
    float getSkidmarkWidth();
    float getBrakeBias();
    float getRotateAngle();
    Vector3 getPivotAxis();
    float getSteeringAngle();
    void setSteeringAngle(float steeringAngle);
    Vector3 getFrontNormal();
    void setFrontNormal(Vector3 frontNormal);
    Vector3 getOutsideNormal();
    void setOutsideNormal(Vector3 outsideNormal);
    Vector3 getOutsideRightNormal();
    Vector3 getCenter();
    void setCenter(Vector3 center);
    Vector3 getCenterVelocity();
    void setCenterVelocity(Vector3 velocity);
    float getAngularVelocity();
    void setAngularVelocity(float angularVelocity);
    void mulAngularVelocityBy(float coeff);
    void updateRotateAngle(float dt);
    SlipRatio getSlipRatio();
    void setSlipRatio(SlipRatio slipRatio);
    float getSlipAngle();
    void setSlipAngle(float slipAngle);
    float getAccumulatedDeflection();
    void setAccumulatedDeflection(float accumulatedDeflection);
    float getDrivenVelocity();
    Vector3 getLongitudinalForce();
    Vector3 getLateralForce();
    Vector3 getRollingResistanceForce();
    Vector3 getSkiddingForce();
    Vector3 getAntiSpinTorque();
    float getLongitudinalForceBeforeNormalize();
    float getLateralForceBeforeNormalize();
    float getSmokeRate();
    void setSmokeRate(float smokeRate);
    float getSkidmarkRate();
    void setSkidmarkRate(float skidmarkRate);
    void setForces(
        Vector3 longitudinalForce,
        Vector3 lateralForce,
        Vector3 rollingResistanceForce,
        Vector3 skiddingForce,
        Vector3 antiSpinTorque,
        float longitudinalForceBeforeNormalize,
        float lateralForceBeforeNormalize);
    void mulLongitudinalForceBy(float coeff);
    void clearAllForces();
    void calculateAngularVelocityByLinear(float vehicleFrontLinearVelocity, float brakeRatio);
    bool hasGroundContact();
    void setGroundContact(bool value);
    bool gotGroundContactThisFrame();
    Vector3 getGroundContactPoint();
    WorldPrimitive* getGroundPrimitive();
    void setGroundContactPoint(Vector3 groundPoint, WorldPrimitive* groundPrimitive);
    bool isFrozen();
    bool isSpinning();
    void clearAllVelocitiesAndForces();
    TransformMatrix4& getModelMatrix();
    void calculateModelMatrix(float chassisRotateAngle, Vector3 chassisRotateAxis);
    WheelState& getPrevState();
    void updatePrevState();
};
