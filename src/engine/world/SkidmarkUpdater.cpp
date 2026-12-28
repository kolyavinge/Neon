#include <common/Constants.h>
#include <engine/world/SkidmarkUpdater.h>
#include <lib/calc/Vector3.h>
#include <model/vehicle/Wheel.h>
#include <model/world/Skidmarks.h>
#include <model/world/WorldSegment.h>

void SkidmarkUpdater::update(Collection<Vehicle>& vehicles, WorldSegmentCollection& segmentCollection) {
    for (int i = 0; i < vehicles.getCount(); i++) {
        Vehicle& vehicle = vehicles[i];
        for (int j = 0; j < Constants::wheelsCount; j++) {
            Wheel& wheel = vehicle.getWheel(j);
            if (wheel.getCenterVelocity().isZero()) continue;
            WheelState& prevState = wheel.getPrevState();
            float currentSkidmarkRate = wheel.getSkidmarkRate();
            if (prevState.skidmarkRate == 0.0f && currentSkidmarkRate == 0.0f) continue;
            WorldSegment& segment = segmentCollection.getWorldSegmentForPoint(wheel.getGroundContactPoint());
            Skidmarks& skidmarks = segment.getSkidmarks();
            Vector3 lineFrom, lineTo;
            if (prevState.hasGroundContact && wheel.hasGroundContact()) {
                lineFrom = prevState.groundContactPoint;
                lineTo = wheel.getGroundContactPoint();
            } else if (!prevState.hasGroundContact && wheel.hasGroundContact()) {
                lineFrom = wheel.getGroundContactPoint();
                lineFrom.subMultiplied(wheel.getCenterVelocity().getNormalized(), 0.1f);
                lineTo = wheel.getGroundContactPoint();
            } else { // prevState.hasGroundContact && !wheel.hasGroundContact()
                lineFrom = prevState.groundContactPoint;
                lineTo = prevState.groundContactPoint;
                lineTo.addMultiplied(wheel.getCenterVelocity().getNormalized(), 0.1f);
            }
            float densityFrom = prevState.skidmarkRate;
            float densityTo = currentSkidmarkRate;
            // prevent z-fighting
            lineFrom.z += 0.01f;
            lineTo.z += 0.01f;
            skidmarks.addSkidmark(
                vehicle.getChassisUpNormal(),
                prevState.outsideRightNormal, wheel.getOutsideRightNormal(),
                lineFrom, lineTo,
                densityFrom, densityTo,
                wheel.getSkidmarkWidth());
        }
    }
}
