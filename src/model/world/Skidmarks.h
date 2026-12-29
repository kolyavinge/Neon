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
    inline static const int dataElementsBeforeFirstVertex = 3;
    inline static const int skidmarkDataLength = dataElementsBeforeFirstVertex + polygonsOnSkidmark * verticesOnPolygon * dataElementsOnVertex;

public:
    inline static const int maxSkidmarksDataLength = Constants::maxSkidmarksCountInSegment * skidmarkDataLength;

private:
    int _lastSkidmarkIndex;
    int _skidmarksCount;
    // [нормаль к земле, первая точка x, y, z, alpha, вторая точка, ..., шестая]
    // такой способ хранения удобен для последующей предачи в шейдер
    Array<float, maxSkidmarksDataLength> _skidmarksData;
    Material _material;

public:
    Skidmarks(Material material);
    void addSkidmark(
        Vector3 groundFrontNormal,
        Vector3 rightNormalFrom, Vector3 rightNormalTo,
        Vector3 lineFrom, Vector3 lineTo,
        float densityFrom, float densityTo,
        float width);
    int getSkidmarksCount();
    float* getSkidmarksData();
    int getSkidmarksDataLength();
    Material& getMaterial();

private:
    bool tryAppendToLast(
        Vector3 groundFrontNormal,
        Vector3 rightNormalFrom, Vector3 rightNormalTo,
        Vector3 lineFrom, Vector3 lineTo,
        float densityTo,
        float width);
    void addNew(
        Vector3 groundFrontNormal,
        Vector3 rightNormalFrom, Vector3 rightNormalTo,
        Vector3 lineFrom, Vector3 lineTo,
        float densityFrom, float densityTo,
        float width);
    int getLastSkidmarksDataIndex();
};
