#pragma once

#include <lib/calc/TransformMatrix4.h>
#include <lib/calc/Vector3.h>
#include <lib/system.h>
#include <model/common/Light.h>

enum class WorldObjectKind {
    metalFence1,
    streetLight1,
    building1,
    tree1,
    _count
};

class WrongWorldObjectKindException : public Exception {};

class WorldObjectData : public Object {

public:
    static float getFenceLengthFor(WorldObjectKind kind);
    static float getFenceHeightFor(WorldObjectKind kind);
    static float getHightFor(WorldObjectKind kind);
    static Vector3 getLightPositionFor(WorldObjectKind kind);
    static Vector3 getLightDirectionFor(WorldObjectKind kind);
};

class WorldObject : public Object {

    WorldObjectKind _kind;
    Vector3 _basePoint;
    List<Vector3> _boundaryPoints;
    Vector3 _frontNormal;
    Vector3 _upNormal;
    bool _hasLight;
    Light _light;
    TransformMatrix4 _modelMatrix;

public:
    WorldObject();
    WorldObject(
        WorldObjectKind kind,
        Vector3 basePoint,
        Collection<Vector3>& boundaryPoints,
        Vector3 frontNormal,
        Vector3 upNormal,
        float scale = 1.0f);

    WorldObjectKind getKind();
    Collection<Vector3>& getBoundaryPoints();
    bool hasLight();
    Light& getLight();
    void setLight(Light light);
    TransformMatrix4& getModelMatrix();

private:
    void calculateModelMatrix(float scale);
};
