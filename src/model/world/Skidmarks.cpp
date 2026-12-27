#include <model/world/Skidmarks.h>

Skidmarks::Skidmarks(Material material) {
    _lastSkidmarkIndex = 0;
    _skidmarksCount = 0;
    _material = material;
}

void Skidmarks::addSkidmark(Vector3 rightNormal, Vector3 lineFrom, Vector3 lineTo, float densityFrom, float densityTo, float width) {
    float widthHalf = width / 2.0f;

    // points of polygons
    Vector3 leftLineFrom = lineFrom;
    leftLineFrom.subMultiplied(rightNormal, widthHalf);

    Vector3 rightLineFrom = lineFrom;
    rightLineFrom.addMultiplied(rightNormal, widthHalf);

    Vector3 leftLineTo = lineTo;
    leftLineTo.subMultiplied(rightNormal, widthHalf);

    Vector3 rightLineTo = lineTo;
    rightLineTo.addMultiplied(rightNormal, widthHalf);

    int dataIndex = getLastSkidmarksDataIndex();

    // first polygon
    _skidmarksData[dataIndex++] = leftLineFrom.x;
    _skidmarksData[dataIndex++] = leftLineFrom.y;
    _skidmarksData[dataIndex++] = leftLineFrom.z;
    _skidmarksData[dataIndex++] = densityFrom;

    _skidmarksData[dataIndex++] = rightLineFrom.x;
    _skidmarksData[dataIndex++] = rightLineFrom.y;
    _skidmarksData[dataIndex++] = rightLineFrom.z;
    _skidmarksData[dataIndex++] = densityFrom;

    _skidmarksData[dataIndex++] = rightLineTo.x;
    _skidmarksData[dataIndex++] = rightLineTo.y;
    _skidmarksData[dataIndex++] = rightLineTo.z;
    _skidmarksData[dataIndex++] = densityTo;

    // second polygon
    _skidmarksData[dataIndex++] = leftLineFrom.x;
    _skidmarksData[dataIndex++] = leftLineFrom.y;
    _skidmarksData[dataIndex++] = leftLineFrom.z;
    _skidmarksData[dataIndex++] = densityFrom;

    _skidmarksData[dataIndex++] = rightLineTo.x;
    _skidmarksData[dataIndex++] = rightLineTo.y;
    _skidmarksData[dataIndex++] = rightLineTo.z;
    _skidmarksData[dataIndex++] = densityTo;

    _skidmarksData[dataIndex++] = leftLineTo.x;
    _skidmarksData[dataIndex++] = leftLineTo.y;
    _skidmarksData[dataIndex++] = leftLineTo.z;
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
