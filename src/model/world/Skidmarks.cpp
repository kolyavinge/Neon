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
    bool appended = tryAppendToLast(groundFrontNormal, rightNormalFrom, rightNormalTo, lineFrom, lineTo, densityTo, width);
    if (!appended) {
        addNew(groundFrontNormal, rightNormalFrom, rightNormalTo, lineFrom, lineTo, densityFrom, densityTo, width);
    }
}

bool Skidmarks::tryAppendToLast(
    Vector3 groundFrontNormal,
    Vector3 rightNormalFrom, Vector3 rightNormalTo,
    Vector3 lineFrom, Vector3 lineTo,
    float densityTo,
    float width) {
    return false;
    int dataIndex = getLastSkidmarksDataIndex();
    dataIndex -= Constants::wheelsCount * skidmarkDataLength;
    if (dataIndex < 0) return false;
    Vector3 lastGroundFrontNormal(_skidmarksData[dataIndex], _skidmarksData[dataIndex + 1], _skidmarksData[dataIndex + 2]);
    dataIndex += 3;
    if (!groundFrontNormal.isCollinear(lastGroundFrontNormal)) return false;
    float widthHalf = width / 2.0f;
    Vector3 leftFrom = lineFrom;
    leftFrom.subMultiplied(rightNormalFrom, widthHalf);
    Vector3 rightFrom = lineFrom;
    rightFrom.addMultiplied(rightNormalFrom, widthHalf);
    dataIndex += 4 * dataElementsOnVertex; // skip four points
    int lastRightToDataIndex = dataIndex;
    Vector3 lastRightTo(_skidmarksData[dataIndex], _skidmarksData[dataIndex + 1], _skidmarksData[dataIndex + 2]);
    dataIndex += 3;
    if (!rightFrom.equals(lastRightTo, 0.01f)) return false;
    dataIndex++; // skip density
    int lastLeftToDataIndex = dataIndex;
    Vector3 lastLeftTo(_skidmarksData[dataIndex], _skidmarksData[dataIndex + 1], _skidmarksData[dataIndex + 2]);
    if (!leftFrom.equals(lastLeftTo, 0.01f)) return false;
    Vector3 leftTo = lineTo;
    leftTo.subMultiplied(rightNormalTo, widthHalf);
    Vector3 rightTo = lineTo;
    rightTo.addMultiplied(rightNormalTo, widthHalf);
    _skidmarksData[lastRightToDataIndex++] = rightTo.x;
    _skidmarksData[lastRightToDataIndex++] = rightTo.y;
    _skidmarksData[lastRightToDataIndex++] = rightTo.z;
    _skidmarksData[lastRightToDataIndex] = densityTo;
    _skidmarksData[lastLeftToDataIndex++] = leftTo.x;
    _skidmarksData[lastLeftToDataIndex++] = leftTo.y;
    _skidmarksData[lastLeftToDataIndex++] = leftTo.z;
    _skidmarksData[lastLeftToDataIndex] = densityTo;

    return true;
}

void Skidmarks::addNew(
    Vector3 groundFrontNormal,
    Vector3 rightNormalFrom, Vector3 rightNormalTo,
    Vector3 lineFrom, Vector3 lineTo,
    float densityFrom, float densityTo,
    float width) {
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
