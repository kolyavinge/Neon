#pragma once

#include <common/Constants.h>
#include <lib/calc/Vector3.h>
#include <lib/system.h>
#include <render/lib/Material.h>

class Skidmarks : public Object {

private:
    inline static const int polygonsOnSkidmark = 2;
    inline static const int verticesOnPolygon = 3;
    inline static const int dataElementsOnVertex = 4;
    inline static const int skidmarkDataLength = polygonsOnSkidmark * verticesOnPolygon * dataElementsOnVertex;

public:
    inline static const int maxSkidmarksDataLength = Constants::maxSkidmarksCountInSegment * skidmarkDataLength;

private:
    int _lastSkidmarkIndex;
    int _skidmarksCount;
    Array<float, maxSkidmarksDataLength> _skidmarksData;
    Material _material;

public:
    Skidmarks(Material material);
    void addSkidmark(Vector3 rightNormal, Vector3 lineFrom, Vector3 lineTo, float densityFrom, float densityTo, float width);
    int getSkidmarksCount();
    float* getSkidmarksData();
    int getSkidmarksDataLength();
    Material& getMaterial();

private:
    int getLastSkidmarksDataIndex();
};
