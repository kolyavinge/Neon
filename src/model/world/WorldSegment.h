#pragma once

#include <lib/calc/Vector3.h>
#include <lib/system.h>
#include <model/common/Light.h>
#include <model/common/Particles.h>
#include <model/common/common.h>
#include <model/world/Skidmarks.h>
#include <model/world/WorldObject.h>
#include <model/world/WorldPrimitive.h>

class WorldObjectKindInfo : public Object {

public:
    WorldObjectKind kind;
    int count;

    WorldObjectKindInfo();
    WorldObjectKindInfo(WorldObjectKind k, int cnt);
};

class WorldSegment : public Object {

    int _id;
    bool _hasChildren;
    List<WorldPrimitive*> _groundPrimitives;
    List<WorldPrimitive*> _barrierPrimitives;
    List<WorldPrimitive*> _groundAndBarrierPrimitives;
    List<WorldObject*> _worldObjects;
    List<WorldObjectKindInfo> _worldObjectKindInfo;
    Array<List<float>, WorldObjectKind::_count> _worldObjectModelMatrices;
    List<Line*> _outerCorners;
    List<Light*> _lights;
    Particles* _wheelSmokeParticles;
    Skidmarks* _skidmarks;
    List<WorldSegment*> _leafSegments;
    Rect2d _boundaryBox;
    Vector3 _center;

public:
    WorldSegment();
    ~WorldSegment();
    int getId();
    void setId(int id);
    bool hasChildren();
    void setHasChildren(bool value);
    void initParticles();
    void initSkidmarks();
    Collection<WorldPrimitive*>& getGroundPrimitives();
    Collection<WorldPrimitive*>& getBarrierPrimitives();
    Collection<WorldPrimitive*>& getGroundAndBarrierPrimitives();
    Collection<WorldObject*>& getWorldObjects();
    Collection<WorldObjectKindInfo>& getWorldObjectKindInfo();
    List<float>& getWorldObjectModelMatricesFor(WorldObjectKind kind);
    Collection<Line*>& getOuterCorners();
    Collection<Light*>& getLights();
    Particles& getWheelSmokeParticles();
    Skidmarks& getSkidmarks();
    Rect2d& getBoundaryBox();
    Vector3 getCenter();
    Collection<WorldSegment*>& getLeafSegments();
    void setGroundPrimitives(Collection<WorldPrimitive>& primitives);
    void setBarrierPrimitives(Collection<WorldPrimitive>& primitives);
    void setWorldObjects(Collection<WorldObject>& objects);
    void setOuterCorners(Collection<Line>& outerCorners);
    void setLights(Collection<Light>& lights);
    void addGroundPrimitive(WorldPrimitive& primitive);
    void addBarrierPrimitive(WorldPrimitive& primitive);
    void addWorldObject(WorldObject& object);
    void addOuterCorner(Line& outerCorner);
    void addLight(Light& light);
    void addLeafSegment(WorldSegment& segment);
    void addLeafSegments(Collection<WorldSegment*>& segments);
    void calculateBoundaryBox();

    template <class T>
    void forEachLeafSegment(T&& action) {
        if (_leafSegments.getCount() > 0) {
            for (int i = 0; i < _leafSegments.getCount(); i++) {
                action(*_leafSegments[i]);
            }
        } else {
            action(*this);
        }
    }
};
