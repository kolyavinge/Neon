#pragma once

#include <lib/calc/Plane.h>
#include <lib/calc/Vector3.h>
#include <lib/collections/BSPTree.h>
#include <lib/system.h>
#include <model/world/Track.h>
#include <model/world/WorldSegment.h>

class WorldSegmentTreeBuilder : public Object, private IBSPTreeBuilder<WorldSegment> {

    Track* _track;

public:

    WorldSegmentTreeBuilder();
    void build(Track& track, BSPTree<WorldSegment>& segmentTree);

private:
    enum class SplittedPosition {
        front,
        back,
        frontAndBack
    };

    void initRoot(WorldSegment& rootSegment);
    void initNodes(WorldSegment& parentSegment, Plane& splitPlane, WorldSegment& frontChildSegment, WorldSegment& backChildSegment);
    SplittedPosition getSplittedPosition(Plane& splitPlane, Collection<Vector3>& points);
    SplittedPosition getSplittedPosition(Plane& splitPlane, Vector3 point);
    void removeEmptySegments(BSPTree<WorldSegment>& segmentTree);
    void setIdForAllSegments(BSPTree<WorldSegment>& segmentTree);
    void joinLightsForSegments(BSPTree<WorldSegment>& segmentTree);
    void addLeafSegmentsToParents(BSPTree<WorldSegment>& segmentTree);
    void initLeafSegments(BSPTree<WorldSegment>& segmentTree);
};
