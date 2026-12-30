#include <common/Constants.h>
#include <engine/world/WheelGroundContactLogic.h>

WheelGroundContactLogic::WheelGroundContactLogic() {
    _segmentCollection = nullptr;
}

void WheelGroundContactLogic::init(WorldSegmentCollection& segmentCollection) {
    _segmentCollection = &segmentCollection;
}

bool WheelGroundContactLogic::resolveWheelGroundContacts(Vehicle& vehicle) {
    int wheelsWithSameGroundContact = 0;
    float vehicleLinearVelocity = vehicle.getLinearVelocity().getLength();
    bool isVehicleStopped = Numeric::floatEquals(vehicleLinearVelocity, 0.0f, Constants::linearVelocityEps);
    Vector3 chassisUpNormal = vehicle.getChassisUpNormal();
    float collisionEps = vehicleLinearVelocity > 15.0f ? 0.001f : 0.0001f;
    for (int wheelIndex = 0; wheelIndex < Constants::wheelsCount; wheelIndex++) {
        Wheel& wheel = vehicle.getWheel(wheelIndex);
        Spring& spring = vehicle.getSpring(wheelIndex);
        Vector3 rayFromPosition = spring.getPosition();
        Vector3 rayToPosition = rayFromPosition;
        rayToPosition.subMultiplied(chassisUpNormal, spring.getMaxLength());
        rayToPosition.subMultiplied(chassisUpNormal, wheel.getRadius());
        // берем примитивы из сегмента в котором находится пружинка, а не колесо
        // ибо к этому моменту пружинки находятся на своих новых позициях, а колёса нет
        Collection<WorldPrimitive*>& groundPrimitives = _segmentCollection->getGroundPrimitivesForSpring(spring);
        Vector3 newGroundContactPoint;
        bool hasNewGroundContact = false;
        for (int groundIndex = 0; groundIndex < groundPrimitives.getCount(); groundIndex++) {
            WorldPrimitive& groundPrimitive = *groundPrimitives[groundIndex];
            hasNewGroundContact = groundPrimitive.hasCollision(rayFromPosition, rayToPosition, collisionEps, output newGroundContactPoint);
            if (!hasNewGroundContact) continue;
            if (wheelHasSameGroundContact(isVehicleStopped, hasNewGroundContact, wheel, groundPrimitive, newGroundContactPoint)) {
                wheelsWithSameGroundContact++;
            } else {
                setGroundContact(wheel, newGroundContactPoint, groundPrimitive, chassisUpNormal);
            }
            break;
        }
        if (!hasNewGroundContact) {
            resetGroundContact(wheel, spring, chassisUpNormal);
        }
    }

    bool wheelsHaveNewGroundContacts = wheelsWithSameGroundContact != Constants::wheelsCount;

    return wheelsHaveNewGroundContacts;
}

bool WheelGroundContactLogic::wheelHasSameGroundContact(
    bool isVehicleStopped, bool hasNewGroundContact, Wheel& wheel, WorldPrimitive& groundPrimitive, Vector3 newGroundContactPoint) {
    // алгоритм поиска точки пересечения колеса с землей не будет выдавать одну и ту же точку, если колесо стоит на месте
    // по этому проверяем, равна ли новая точка и предыдущая (с заданной точностью)
    // если равна, то считаем что колесо не двигалось
    return
        isVehicleStopped &&
        hasNewGroundContact &&
        wheel.hasGroundContact() &&
        Numeric::floatEquals(wheel.getAngularVelocity(), 0.0f, Constants::angularVelocityEps) &&
        Object::referenceEquals(*wheel.getGroundPrimitive(), groundPrimitive) &&
        wheel.getGroundContactPoint().getLengthTo(newGroundContactPoint) < 0.0001f;
}

void WheelGroundContactLogic::setGroundContact(Wheel& wheel, Vector3 newGroundContactPoint, WorldPrimitive& groundPrimitive, Vector3 chassisUpNormal) {
    wheel.setGroundContact(true);
    wheel.setGroundContactPoint(newGroundContactPoint, &groundPrimitive);
    Vector3 newWheelCenter = newGroundContactPoint;
    newWheelCenter.addMultiplied(chassisUpNormal, wheel.getRadius());
    wheel.setCenter(newWheelCenter);
}

void WheelGroundContactLogic::resetGroundContact(Wheel& wheel, Spring& spring, Vector3 chassisUpNormal) {
    wheel.setGroundContact(false);
    wheel.setGroundContactPoint(Vector3(), nullptr);
    Vector3 newWheelCenter = spring.getPosition();
    newWheelCenter.subMultiplied(chassisUpNormal, spring.getMaxLength());
    wheel.setCenter(newWheelCenter);
}
