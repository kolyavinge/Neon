#include <common/constants.h>
#include <lib/calc/Math.h>
#include <lib/calc/TransformMatrix4.h>
#include <model/common/Light.h>
#include <model/world/WorldObjectBuilder.h>

WorldObjectBuilder::WorldObjectBuilder() {
    _resultPrimitives = nullptr;
    _resultObjects = nullptr;
    _groundPrimitives = nullptr;
    _outerCorners = nullptr;
    _kind = (WorldObjectKind)-1;
    _angle = 0.0f;
    _isCollisionEnable = true;
    _isRandomRotationEnable = false;
    _isRandomScaleEnable = false;
    _randomScaleFrom = 0.0f;
    _randomScaleTo = 0.0f;
    _count = 1;
}

WorldObjectBuilder& WorldObjectBuilder::setWorldPrimitiveResultList(List<WorldPrimitive>& resultPrimitives) {
    _resultPrimitives = &resultPrimitives;
    return *this;
}

WorldObjectBuilder& WorldObjectBuilder::setWorldObjectResultList(List<WorldObject>& resultObjects) {
    _resultObjects = &resultObjects;
    return *this;
}

WorldObjectBuilder& WorldObjectBuilder::setGroundPrimitives(List<WorldPrimitive>& groundPrimitives) {
    _groundPrimitives = &groundPrimitives;
    return *this;
}

WorldObjectBuilder& WorldObjectBuilder::setOuterCorners(List<Line>& outerCorners) {
    _outerCorners = &outerCorners;
    return *this;
}

WorldObjectBuilder& WorldObjectBuilder::setKind(WorldObjectKind kind) {
    Assert::isTrue(
        kind == WorldObjectKind::streetLight1 ||
        kind == WorldObjectKind::building1 ||
        kind == WorldObjectKind::tree1);

    _kind = kind;

    return *this;
}

WorldObjectBuilder& WorldObjectBuilder::setPosition(Vector3 position) {
    _position = position;
    return *this;
}

WorldObjectBuilder& WorldObjectBuilder::setRotation(float angle) {
    _angle = angle;
    return *this;
}

WorldObjectBuilder& WorldObjectBuilder::setColor(float intensity, Vector3 color) {
    _color = color;
    _color.setLength(intensity);

    return *this;
}

WorldObjectBuilder& WorldObjectBuilder::setOffset(Vector3 offset) {
    _offset = offset;
    return *this;
}

WorldObjectBuilder& WorldObjectBuilder::enableCollision(bool enable) {
    _isCollisionEnable = enable;
    return *this;
}

WorldObjectBuilder& WorldObjectBuilder::setRandomRotation() {
    _isRandomRotationEnable = true;
    return *this;
}

WorldObjectBuilder& WorldObjectBuilder::setRandomScale(float from, float to) {
    _isRandomScaleEnable = true;
    _randomScaleFrom = from;
    _randomScaleTo = to;

    return *this;
}

WorldObjectBuilder& WorldObjectBuilder::setCount(int count) {
    _count = count;
    return *this;
}

WorldObjectBuilder& WorldObjectBuilder::build() {
    Array<Vector3, 1> boundaryPoints;
    for (int i = 0; i < _count; i++) {
        _position.z = getGroundZ(_position);
        boundaryPoints[0] = _position;
        Vector3 frontNormal = Math::rotatePoint(CommonConstants::frontAxis, _angle, CommonConstants::upAxis, CommonConstants::axisOrigin);
        if (_isRandomRotationEnable) {
            frontNormal = Math::rotatePoint(frontNormal, _rand.getFloat(-Math::piDouble, Math::piDouble), CommonConstants::upAxis, CommonConstants::axisOrigin);
        }
        float scale = 1.0f;
        if (_isRandomScaleEnable) {
            scale = _rand.getFloat(_randomScaleFrom, _randomScaleTo);
        }
        WorldObject object(_kind, _position, boundaryPoints, frontNormal, CommonConstants::upAxis, scale);
        makeLightIfNeed(object);
        _resultObjects->add(object);
        if (_isCollisionEnable) {
            Vector3 from = _position;
            Vector3 to = _position;
            to.addMultiplied(CommonConstants::upAxis, WorldObjectData::getHightFor(_kind));
            _outerCorners->addByValue(Line(from, to));
        }
        _position.add(_offset);
    }

    _isCollisionEnable = true;
    _isRandomRotationEnable = false;
    _isRandomScaleEnable = false;
    _count = 1;

    return *this;
}

float WorldObjectBuilder::getGroundZ(Vector3 position) {
    Vector3 rayFrom = position, rayTo = position;
    rayFrom.z -= 2.0f;
    rayTo.z += 2.0f;
    Vector3 collisionPoint;
    for (int i = 0; i < _groundPrimitives->getCount(); i++) {
        WorldPrimitive& pr = (*_groundPrimitives)[i];
        if (pr.hasCollision(rayFrom, rayTo, 0.01f, output collisionPoint)) {
            return collisionPoint.z;
        }
    }
    Assert::fail();

    return 0.0f;
}

void WorldObjectBuilder::makeLightIfNeed(WorldObject& object) {
    if (object.getKind() == WorldObjectKind::streetLight1) {
        TransformMatrix4 translate, rotate, translateAndRotate;
        translate.translate(_position.x, _position.y, _position.z);
        rotate.rotate(_angle, CommonConstants::upAxis);
        translateAndRotate = translate;
        translateAndRotate.mul(rotate);
        Vector3 lightPosition = translateAndRotate.mulPoint(WorldObjectData::getLightPositionFor(_kind));
        Vector3 lightDirection = rotate.mulVector(WorldObjectData::getLightDirectionFor(_kind));
        Light light;
        light.setPosition(lightPosition);
        light.setDirection(lightDirection);
        light.setColor(_color);
        object.setLight(light);
    }
}
