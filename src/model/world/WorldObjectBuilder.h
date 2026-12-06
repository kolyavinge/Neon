#pragma once

#include <lib/Random.h>
#include <lib/calc/Vector3.h>
#include <lib/system.h>
#include <model/common/common.h>
#include <model/world/WorldObject.h>
#include <model/world/WorldPrimitive.h>

class WorldObjectBuilder : public Object {

    List<WorldPrimitive>* _resultPrimitives;
    List<WorldObject>* _resultObjects;
    List<WorldPrimitive>* _groundPrimitives;
    List<Line>* _outerCorners;
    WorldObjectKind _kind;
    Vector3 _position;
    float _angle;
    Vector3 _color;
    Vector3 _offset;
    bool _isCollisionEnable;
    bool _isRandomRotationEnable;
    bool _isRandomScaleEnable;
    float _randomScaleFrom;
    float _randomScaleTo;
    int _count;
    Random _rand;

public:
    WorldObjectBuilder();
    WorldObjectBuilder& setWorldPrimitiveResultList(List<WorldPrimitive>& resultPrimitives);
    WorldObjectBuilder& setWorldObjectResultList(List<WorldObject>& resultObjects);
    WorldObjectBuilder& setGroundPrimitives(List<WorldPrimitive>& groundPrimitives);
    WorldObjectBuilder& setOuterCorners(List<Line>& outerCorners);
    WorldObjectBuilder& setKind(WorldObjectKind kind);
    WorldObjectBuilder& setPosition(Vector3 position);
    WorldObjectBuilder& setRotation(float angle);
    WorldObjectBuilder& setColor(float intensity, Vector3 color);
    WorldObjectBuilder& setOffset(Vector3 offset);
    WorldObjectBuilder& enableCollision(bool enable);
    WorldObjectBuilder& setRandomRotation();
    WorldObjectBuilder& setRandomScale(float from, float to);
    WorldObjectBuilder& setCount(int count);
    WorldObjectBuilder& build();

private:
    float getGroundZ(Vector3 position);
    void makeLightIfNeed(WorldObject& object);
};
