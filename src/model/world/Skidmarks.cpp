#include <model/world/Skidmarks.h>

Skidmarks::Skidmarks(Material material) {
    _lastSkidmarkIndex = 0;
    _skidmarksCount = 0;
    _material = material;
}

void Skidmarks::addSkidmark(
    Vector3 groundFrontNormal,
    Vector3 rightNormalFrom, Vector3 rightNormalTo,
    Vector3 lineFrom, Vector3 lineTo,
    float densityFrom, float densityTo,
    float width) {
    // коммит c6612e17e11c07a0a8f8081dc0d655f344e634d4. tryAppendToLast().

    float widthHalf = width / 2.0f;

    // points of polygons
    Vector3 leftFrom = lineFrom;
    leftFrom.subMultiplied(rightNormalFrom, widthHalf);
    Vector3 rightFrom = lineFrom;
    rightFrom.addMultiplied(rightNormalFrom, widthHalf);
    Vector3 leftTo = lineTo;
    leftTo.subMultiplied(rightNormalTo, widthHalf);
    Vector3 rightTo = lineTo;
    rightTo.addMultiplied(rightNormalTo, widthHalf);

    int dataIndex = getLastSkidmarksDataIndex();

    _skidmarksData[dataIndex++] = groundFrontNormal.x;
    _skidmarksData[dataIndex++] = groundFrontNormal.y;
    _skidmarksData[dataIndex++] = groundFrontNormal.z;

    // first polygon
    _skidmarksData[dataIndex++] = leftFrom.x;
    _skidmarksData[dataIndex++] = leftFrom.y;
    _skidmarksData[dataIndex++] = leftFrom.z;
    _skidmarksData[dataIndex++] = densityFrom;

    _skidmarksData[dataIndex++] = rightFrom.x;
    _skidmarksData[dataIndex++] = rightFrom.y;
    _skidmarksData[dataIndex++] = rightFrom.z;
    _skidmarksData[dataIndex++] = densityFrom;

    _skidmarksData[dataIndex++] = rightTo.x;
    _skidmarksData[dataIndex++] = rightTo.y;
    _skidmarksData[dataIndex++] = rightTo.z;
    _skidmarksData[dataIndex++] = densityTo;

    // second polygon
    _skidmarksData[dataIndex++] = leftFrom.x;
    _skidmarksData[dataIndex++] = leftFrom.y;
    _skidmarksData[dataIndex++] = leftFrom.z;
    _skidmarksData[dataIndex++] = densityFrom;

    _skidmarksData[dataIndex++] = rightTo.x;
    _skidmarksData[dataIndex++] = rightTo.y;
    _skidmarksData[dataIndex++] = rightTo.z;
    _skidmarksData[dataIndex++] = densityTo;

    _skidmarksData[dataIndex++] = leftTo.x;
    _skidmarksData[dataIndex++] = leftTo.y;
    _skidmarksData[dataIndex++] = leftTo.z;
    _skidmarksData[dataIndex++] = densityTo;

    if (_skidmarksCount < Constants::maxSkidmarksCountInSegment) {
        _skidmarksCount++;
    }

    // cycle collection
    _lastSkidmarkIndex++;
    if (_lastSkidmarkIndex == Constants::maxSkidmarksCountInSegment) {
        _lastSkidmarkIndex = 0;
    }
}

int Skidmarks::getSkidmarksCount() {
    return _skidmarksCount;
}

float* Skidmarks::getSkidmarksData() {
    return _skidmarksData.getItemsPointer();
}

int Skidmarks::getSkidmarksDataLength() {
    return _skidmarksCount * skidmarkDataLength;
}

int Skidmarks::getLastSkidmarksDataIndex() {
    return _lastSkidmarkIndex * skidmarkDataLength;
}

Material& Skidmarks::getMaterial() {
    return _material;
}
