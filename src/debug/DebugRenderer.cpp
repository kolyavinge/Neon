#include <common/Constants.h>
#include <debug/DebugRenderer.h>
#include <lib/calc/UnitConverter.h>
#include <lib/calc/Vector3.h>
#include <model/common/Camera.h>
#include <model/common/common.h>
#include <model/vehicle/Body.h>
#include <model/vehicle/Spring.h>
#include <model/vehicle/Wheel.h>
#include <model/world/WorldSegment.h>
#include <render/lib/opengl.h>

DebugRenderer::DebugRenderer() {
    _gameWorld = nullptr;
}

void DebugRenderer::setGameWorld(GameWorld& gameWorld) {
    _gameWorld = &gameWorld;
}

void DebugRenderer::renderDebugInfo(Camera& camera, IGameObjectVisibility& objectVisibility) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(
        UnitConverter::radiansToDegrees(camera.getVerticalViewAngle()),
        Constants::screenAspect,
        Constants::minPerspectiveDepth,
        Constants::maxPerspectiveDepth);
    Vector3 lookAtPosition = camera.getPosition();
    lookAtPosition.add(camera.getLookDirection());
    gluLookAt(camera.getPosition(), lookAtPosition, Constants::upAxis);
    for (int segmentIndex = 0; segmentIndex < objectVisibility.getVisibleSegments().getCount(); segmentIndex++) {
        WorldSegment& visibleSegment = *objectVisibility.getVisibleSegments()[segmentIndex];
        //renderGround(visibleSegment.getGroundPrimitives());
        renderBarriers(visibleSegment.getBarrierPrimitives());
        renderOuterCorners(visibleSegment.getOuterCorners());
    }
    //renderGrid();
    //renderGlobalAxis();
    Vehicle& vehicle = _gameWorld->getPlayerVehicle();
    renderVehicleWheels(vehicle);
    //renderVehicleBody(vehicle);
    //renderVehicleChassis(vehicle);
    //renderVehicleAxis(vehicle);
}

void DebugRenderer::renderVehicleWheels(Vehicle& vehicle) {
    for (int i = 0; i < Constants::wheelsCount; i++) {
        Wheel& wheel = vehicle.getWheel(i);
        glColor3f(0.8f, 0.8f, 0.8f);

        // wheel circle
        glPushMatrix();
        glTranslatef(wheel.getCenter());
        glRotatef(UnitConverter::radiansToDegrees(wheel.getSteeringAngle()), vehicle.getChassisUpNormal());
        glRotatef(UnitConverter::radiansToDegrees(vehicle.getChassisRotateAngle()), vehicle.getChassisRotateAxis());
        glDrawCircleYZ(wheel.getRadius(), 16);
        glPopMatrix();

        // angle line
        glPushMatrix();
        glTranslatef(wheel.getCenter());
        glRotatef(UnitConverter::radiansToDegrees(wheel.getRotateAngle()), wheel.getOutsideNormal());
        glRotatef(UnitConverter::radiansToDegrees(wheel.getSteeringAngle()), vehicle.getChassisUpNormal());
        glRotatef(UnitConverter::radiansToDegrees(vehicle.getChassisRotateAngle()), vehicle.getChassisRotateAxis());
        glBegin(GL_LINES);
        glVertex3f(0.0f, 0.0f, 0.0f);
        glVertex3f(0.0f, wheel.getRadius(), 0.0f);
        glEnd();
        glPopMatrix();

        // front normal
        //glPushMatrix();
        //glTranslatef(wheel.getCenter());
        //glColor3f(0.0f, 0.8f, 0.0f);
        //glBegin(GL_LINES);
        //glVertex3f(0.0f, 0.0f, 0.0f);
        //Vector3 frontNormal = wheel.getFrontNormal();
        //frontNormal.setLength(0.5f);
        //glVertex3f(frontNormal);
        //glEnd();
        //glPopMatrix();

        // outside normal
        //glPushMatrix();
        //glTranslatef(wheel.getCenter());
        //glColor3f(0.0f, 0.8f, 0.0f);
        //glBegin(GL_LINES);
        //glVertex3f(0.0f, 0.0f, 0.0f);
        //Vector3 outsideNormal = wheel.getOutsideNormal();
        //outsideNormal.setLength(0.5f);
        //glVertex3f(outsideNormal);
        //glEnd();
        //glPopMatrix();

        // longitudinal force
        glColor3f(0.0f, 1.0f, 0.0f);
        glPushMatrix();
        glTranslatef(wheel.getCenter());
        glBegin(GL_LINES);
        glVertex3f(0.0f, 0.0f, 0.0f);
        Vector3 force = wheel.getLongitudinalForce();
        force.div(_forceDivider);
        glVertex3f(force);
        glEnd();
        glPopMatrix();

        // lateral force
        glColor3f(0.0f, 0.0f, 1.0f);
        glPushMatrix();
        glTranslatef(wheel.getCenter());
        glBegin(GL_LINES);
        glVertex3f(0.0f, 0.0f, 0.0f);
        force = wheel.getLateralForce();
        force.div(_forceDivider);
        glVertex3f(force);
        glEnd();
        glPopMatrix();

        // rolling resistance force
        glColor3f(1.0f, 0.0f, 0.0f);
        glPushMatrix();
        glTranslatef(wheel.getCenter());
        glBegin(GL_LINES);
        glVertex3f(0.0f, 0.0f, 0.0f);
        force = wheel.getRollingResistanceForce();
        force.div(_forceDivider);
        glVertex3f(force);
        glEnd();
        glPopMatrix();

        // skidding force
        glColor3f(1.0f, 0.0f, 0.0f);
        glPushMatrix();
        glTranslatef(wheel.getCenter());
        glBegin(GL_LINES);
        glVertex3f(0.0f, 0.0f, 0.0f);
        force = wheel.getSkiddingForce();
        force.div(_forceDivider);
        glVertex3f(force);
        glEnd();
        glPopMatrix();

        // spring force
        Spring& spring = vehicle.getSpring(i);
        glColor3f(1.0f, 0.0f, 0.0f);
        glPushMatrix();
        glTranslatef(wheel.getCenter());
        glBegin(GL_LINES);
        glVertex3f(0.0f, 0.0f, 0.0f);
        float springForce = spring.getSpringForce();
        springForce /= _forceDivider;
        glVertex3f(0.0f, 0.0f, -springForce);
        glEnd();
        glPopMatrix();

        // spring
        glColor3f(0.0f, 1.0f, 0.0f);
        glBegin(GL_LINES);
        glVertex3f(spring.getPosition());
        Vector3 springTo = spring.getPosition();
        springTo.subMultiplied(vehicle.getChassisUpNormal(), spring.getLength());
        glVertex3f(springTo);
        glEnd();

        // ground contact point
        if (wheel.hasGroundContact()) {
            glPointSize(10.0f);
            glBegin(GL_POINTS);
            glColor3f(0.0f, 1.0f, 0.0f);
            glVertex3f(wheel.getGroundContactPoint());
            glEnd();
        }
    }
}

void DebugRenderer::renderVehicleBody(Vehicle& vehicle) {
    // body box
    Body& body = vehicle.getBody();
    Collection<Vector3>& bodyPoints = body.getPoints();
    glEnable(GL_DEPTH_TEST);
    glColor3f(0.6f, 0.6f, 0.6f);
    glBegin(GL_LINE_LOOP);
    glVertex3f(bodyPoints[Box3dPoint::bottomDownLeft]);
    glVertex3f(bodyPoints[Box3dPoint::bottomDownRight]);
    glVertex3f(bodyPoints[Box3dPoint::bottomUpRight]);
    glVertex3f(bodyPoints[Box3dPoint::bottomUpLeft]);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex3f(bodyPoints[Box3dPoint::topDownLeft]);
    glVertex3f(bodyPoints[Box3dPoint::topDownRight]);
    glVertex3f(bodyPoints[Box3dPoint::topUpRight]);
    glVertex3f(bodyPoints[Box3dPoint::topUpLeft]);
    glEnd();
    glBegin(GL_LINES);
    glVertex3f(bodyPoints[Box3dPoint::bottomDownLeft]);
    glVertex3f(bodyPoints[Box3dPoint::topDownLeft]);
    glVertex3f(bodyPoints[Box3dPoint::bottomDownRight]);
    glVertex3f(bodyPoints[Box3dPoint::topDownRight]);
    glVertex3f(bodyPoints[Box3dPoint::bottomUpLeft]);
    glVertex3f(bodyPoints[Box3dPoint::topUpLeft]);
    glVertex3f(bodyPoints[Box3dPoint::bottomUpRight]);
    glVertex3f(bodyPoints[Box3dPoint::topUpRight]);
    glEnd();

    // air drag force
    glColor3f(1.0f, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(vehicle.getCenter());
    glTranslatef(0.0f, 0.0f, 1.5f);
    glBegin(GL_LINES);
    glVertex3f(0.0f, 0.0f, 0.0f);
    Vector3 airDragForce = body.getAirDragForce();
    airDragForce.div(_forceDivider);
    glVertex3f(airDragForce);
    glEnd();
    glPopMatrix();

    // rear wing down force
    glColor3f(1.0f, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(body.getRearWingPosition());
    glBegin(GL_LINES);
    glVertex3f(0.0f, 0.0f, 0.0f);
    Vector3 rearWingDownForce = body.getRearWingDownForce();
    rearWingDownForce.div(_forceDivider);
    glVertex3f(rearWingDownForce);
    glEnd();
    glPopMatrix();

    // rear wing drag force
    glColor3f(1.0f, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(body.getRearWingPosition());
    glBegin(GL_LINES);
    glVertex3f(0.0f, 0.0f, 0.0f);
    Vector3 rearWingDragForce = body.getRearWingDragForce();
    rearWingDragForce.div(_forceDivider);
    glVertex3f(rearWingDragForce);
    glEnd();
    glPopMatrix();
    glDisable(GL_DEPTH_TEST);
}

void DebugRenderer::renderVehicleChassis(Vehicle& vehicle) {
    // vehicle linear velocity
    glColor3f(1.0f, 1.0f, 0.0f);
    glPushMatrix();
    glTranslatef(vehicle.getCenter());
    glTranslatef(0.0f, 0.0f, 0.1f);
    glBegin(GL_LINES);
    glVertex3f(0.0f, 0.0f, 0.0f);
    Vector3 linearVelocity = vehicle.getLinearVelocity();
    linearVelocity.div(_velocityDivider);
    glVertex3f(linearVelocity);
    glEnd();
    glPopMatrix();

    // vehicle angular velocity
    glColor3f(0.0f, 1.0f, 1.0f);
    glPushMatrix();
    glTranslatef(vehicle.getCenter());
    glTranslatef(0.0f, 0.0f, 0.1f);
    glBegin(GL_LINES);
    glVertex3f(0.0f, 0.0f, 0.0f);
    Vector3 angularVelocity = vehicle.getAngularVelocity();
    //angularVelocity.div(_velocityDivider);
    glVertex3f(angularVelocity);
    glEnd();
    glPopMatrix();
}

void DebugRenderer::renderVehicleAxis(Vehicle& vehicle) {
    glPushMatrix();
    glTranslatef(vehicle.getCenter());
    glBegin(GL_LINES);

    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(vehicle.getChassisRightNormal());

    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(vehicle.getChassisFrontNormal());

    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(vehicle.getChassisUpNormal());

    glEnd();
    glPopMatrix();
}

void DebugRenderer::renderGround(Collection<WorldPrimitive*>& ground) {
    glEnable(GL_DEPTH_TEST);
    for (int i = 0; i < ground.getCount(); i++) {
        glColor3f(0.1f, 0.1f, 0.4f);
        WorldPrimitive& pr = *ground[i];
        glBegin(GL_LINE_LOOP);
        glVertex3f(pr.getPoints()[0]);
        glVertex3f(pr.getPoints()[1]);
        glVertex3f(pr.getPoints()[2]);
        glVertex3f(pr.getPoints()[3]);
        glEnd();
        // front normal
        //glPushMatrix();
        //glTranslatef(pr.getPoints()[0]);
        //glBegin(GL_LINES);
        //glVertex3f(Vector3());
        //glVertex3f(pr.getFrontNormal());
        //glEnd();
        //glPopMatrix();
    }
    glDisable(GL_DEPTH_TEST);
}

void DebugRenderer::renderBarriers(Collection<WorldPrimitive*>& barriers) {
    glEnable(GL_DEPTH_TEST);
    glColor3f(0.1f, 0.1f, 0.4f);
    for (int i = 0; i < barriers.getCount(); i++) {
        WorldPrimitive& pr = *barriers[i];
        glBegin(GL_LINE_LOOP);
        glVertex3f(pr.getPoints()[0]);
        glVertex3f(pr.getPoints()[1]);
        glVertex3f(pr.getPoints()[2]);
        glVertex3f(pr.getPoints()[3]);
        glEnd();
        // front normal
        glPushMatrix();
        glTranslatef(pr.getCenter());
        glBegin(GL_LINES);
        glVertex3f(Vector3());
        glVertex3f(pr.getFrontNormal());
        glEnd();
        glPopMatrix();
    }
    glDisable(GL_DEPTH_TEST);
}

void DebugRenderer::renderOuterCorners(Collection<Line*>& outerCorders) {
    glEnable(GL_DEPTH_TEST);
    glColor3f(0.4f, 0.0f, 0.0f);
    for (int i = 0; i < outerCorders.getCount(); i++) {
        Line& corner = *outerCorders[i];
        glBegin(GL_LINE_LOOP);
        glVertex3f(corner.startPoint);
        glVertex3f(corner.endPoint);
        glEnd();
    }
    glDisable(GL_DEPTH_TEST);
}

void DebugRenderer::renderGrid() {
    glEnable(GL_DEPTH_TEST);
    const float length = 10.0f * Constants::maxPerspectiveDepth;
    glColor3f(0.05f, 0.05f, 0.05f);
    glBegin(GL_LINES);
    for (float step = -length; step < length; step += 1.0f) {
        glVertex3f(step, -length, 0.0f);
        glVertex3f(step, length, 0.0f);
        glVertex3f(-length, step, 0.0f);
        glVertex3f(length, step, 0.0f);
    }
    glEnd();
    glDisable(GL_DEPTH_TEST);
}

void DebugRenderer::renderGlobalAxis() {
    float axisLength = 10000.0f;
    float color = 0.8f;

    glBegin(GL_LINES);

    glColor3f(color, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(axisLength, 0.0f, 0.0f);

    glColor3f(0.0f, color, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, axisLength, 0.0f);

    glColor3f(0.0f, 0.0f, color);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, axisLength);

    glEnd();
}
