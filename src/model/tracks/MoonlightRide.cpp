#include <common/constants.h>
#include <lib/calc/Math.h>
#include <lib/calc/Vector3.h>
#include <model/tracks/MoonlightRide.h>
#include <model/world/GroundBuilder.h>
#include <model/world/RoadBarrierBuilder.h>
#include <model/world/WorldObjectBuilder.h>
#include <model/world/WorldPrimitive.h>

String MoonlightRide::getName() {
    return String("Moonlight ride");
}

void MoonlightRide::buildInternal() {
    makeGround();
    makeRoadBarriers();
    makeStreetLights();
    //makeBuildings();
    makeTrees();
    _globalLight.setDirection(Vector3(1.0f, -1.0f, -1.0f).getNormalized());
    _globalLight.setColor(Vector3(0.4f));
    setPlayerPosition();
}

void MoonlightRide::makeGround() {
    GroundBuilder builder;
    builder
        .setWorldPrimitiveResultList(_groundPrimitives)
        .setDirections(CommonConstants::rightAxis, CommonConstants::frontAxis)
        .setTextureScale(5.0f);

    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(Vector3(0.0f, 0.0f, 0.0f))
        .setSize(20.0f, 100.0f)
        .build();

    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(builder.getBasePlaneUpLeft())
        .setSize(20.0f, 100.0f)
        .splitDownToUp(20)
        .setSmoothAscendDownToUp(5.0f)
        .build();

    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(builder.getBasePlaneUpLeft())
        .setSize(20.0f, 20.0f)
        .build();

    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(builder.getBasePlaneDownRight())
        .setSize(40.0f, 20.0f)
        .build();

    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(Vector3(builder.getBasePlaneUpRight().x - 20.0f, builder.getBasePlaneUpRight().y, builder.getBasePlaneUpRight().z))
        .setSize(20.0f, 60.0f)
        .build();

    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(Vector3(builder.getBasePlaneUpLeft().x - 20.0f, builder.getBasePlaneUpLeft().y - 20.0f, builder.getBasePlaneUpLeft().z - 2.0f))
        .setSize(20.0f, 20.0f)
        .splitLeftToRight(40)
        .setSmoothAscendLeftToRight(2.0f)
        .build();

    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(Vector3(builder.getBasePlaneDownLeft().x - 20.0f, builder.getBasePlaneDownLeft().y, builder.getBasePlaneDownLeft().z))
        .setSize(20.0f, 20.0f)
        .build();

    // длинная прямая
    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(builder.getBasePlaneUpLeft())
        .setSize(20.0f, 800.0f)
        .build();

    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(Vector3(builder.getBasePlaneUpRight().x, builder.getBasePlaneUpRight().y - 20.0f, builder.getBasePlaneUpRight().z))
        .setSize(100.0f, 20.0f)
        .build();

    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(Vector3(builder.getBasePlaneUpRight().x, builder.getBasePlaneUpRight().y - 60.0f, builder.getBasePlaneUpRight().z))
        .setSize(100.0f, 60.0f)
        .splitLeftToRight(20)
        .setSmoothDescendLeftToRight(3.0f)
        .build();

    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(builder.getBasePlaneDownRight())
        .setSize(100.0f, 20.0f)
        .build();

    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(Vector3(builder.getBasePlaneDownRight().x - 20.0f, builder.getBasePlaneDownRight().y - 20.0f, builder.getBasePlaneDownRight().z + 3.0f))
        .setSize(20.0f, 20.0f)
        .splitDownToUp(40)
        .setSmoothDescendDownToUp(3.0f)
        .build();

    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(Vector3(builder.getBasePlaneDownRight().x - 20.0f, builder.getBasePlaneDownRight().y - 80.0f, builder.getBasePlaneDownRight().z))
        .setSize(20.0f, 80.0f)
        .build();

    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(Vector3(builder.getBasePlaneDownRight().x - 20.0f, builder.getBasePlaneDownRight().y - 40.0f, builder.getBasePlaneDownRight().z - 10.0f))
        .setSize(20.0f, 40.0f)
        .splitDownToUp(100)
        .setSmoothAscendDownToUp(10.0f)
        .build();

    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(Vector3(builder.getBasePlaneDownRight().x - 20.0f, builder.getBasePlaneDownRight().y - 150.0f, builder.getBasePlaneDownRight().z))
        .setSize(20.0f, 150.0f)
        .build();

    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(Vector3(builder.getBasePlaneDownRight().x - 20.0f, builder.getBasePlaneDownRight().y - 50.0f, builder.getBasePlaneDownRight().z - 12.0f))
        .setSize(20.0f, 50.0f)
        .splitDownToUp(40)
        .setSmoothAscendDownToUp(12.0f)
        .build();

    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(Vector3(builder.getBasePlaneDownRight().x - 60.0f, builder.getBasePlaneDownRight().y - 680.0f, builder.getBasePlaneDownRight().z + 10.0f))
        .setSize(60.0f, 680.0f)
        .setSmoothDescendDownToUp(10.0f)
        .build();

    Vector3 basePlaneDownLeft = builder.getBasePlaneDownLeft();
    builder
        .setKind(WorldPrimitiveKind::asphalt1)
        .setBasePlaneDownLeft(Vector3(20.0f, 0.0f, 0.0f))
        .setSize(245.0f, 30.0f)
        .setSmoothDescendLeftToRight(Math::abs(basePlaneDownLeft.z))
        .build();
}

void MoonlightRide::makeRoadBarriers() {
    RoadBarrierBuilder leftBarrierBuilder;
    leftBarrierBuilder
        .setWorldPrimitiveResultList(_barrierPrimitives)
        .setWorldObjectResultList(_worldObjects)
        .setGroundPrimitives(_groundPrimitives)
        .setOuterCorners(_outerCorners)
        .setBarrierOrientation(BarrierOrientation::leftBarrier);

    RoadBarrierBuilder rightBarrierBuilder;
    rightBarrierBuilder
        .setWorldPrimitiveResultList(_barrierPrimitives)
        .setWorldObjectResultList(_worldObjects)
        .setGroundPrimitives(_groundPrimitives)
        .setOuterCorners(_outerCorners)
        .setBarrierOrientation(BarrierOrientation::rightBarrier);

    leftBarrierBuilder
        .setKind(WorldObjectKind::metalFence1)
        .setPosition(Vector3(2.0f, 0.0f, 0.0f))
        .setDirection(Vector3(0.0f, 1.0f, 0.0f))
        .setCount(50)
        .build()
        .calculateZ()
        .setCount(59)
        .build();

    rightBarrierBuilder
        .setKind(WorldObjectKind::metalFence1)
        .setPosition(Vector3(18.0f, 26.0f, 0.0f))
        .setDirection(Vector3(0.0f, 1.0f, 0.0f))
        .setCount(34)
        .build()
        .calculateZ()
        .setCount(53)
        .build();

    // первый поворот

    leftBarrierBuilder
        .rotateDirection(-Math::piQuarter)
        .setCount(1)
        .build()
        .setDirection(Vector3(1.0f, 0.0f, 0.0f))
        .setCount(20)
        .build();

    rightBarrierBuilder
        .rotateDirection(-Math::piQuarter)
        .setCount(1)
        .build()
        .setDirection(Vector3(1.0f, 0.0f, 0.0f))
        .setCount(19)
        .build();

    // второй поворот

    leftBarrierBuilder
        .rotateDirection(Math::piQuarter)
        .setCount(1)
        .build()
        .setDirection(Vector3(0.0f, 1.0f, 0.0f))
        .setCount(21)
        .build()
        .rotateDirection(Math::piQuarter)
        .setCount(1)
        .build()
        .setDirection(Vector3(-1.0f, 0.0f, 0.0f))
        .calculateZ()
        .setCount(20)
        .build()
        .rotateDirection(-Math::piQuarter)
        .setCount(1)
        .build();

    rightBarrierBuilder
        .rotateDirection(Math::piQuarter)
        .setCount(1)
        .build()
        .setDirection(Vector3(0.0f, 1.0f, 0.0f))
        .setCount(37)
        .build()
        .rotateDirection(Math::piQuarter)
        .setCount(1)
        .build()
        .setDirection(Vector3(-1.0f, 0.0f, 0.0f))
        .calculateZ()
        .setCount(19)
        .build()
        .rotateDirection(-Math::piQuarter)
        .setCount(1)
        .build();

    // длинная прямая
    // TODO сделать глухое ограждение, можно повыше, чтобы не видеть пустоту за пределами земли

    leftBarrierBuilder
        .setDirection(Vector3(0.0f, 1.0f, 0.0f))
        .setCount(405)
        .build()
        .rotateDirection(-Math::piQuarter)
        .setCount(1)
        .build()
        .setDirection(Vector3(1.0f, 0.0f, 0.0f))
        .setCount(10)
        .build();

    rightBarrierBuilder
        .setDirection(Vector3(0.0f, 1.0f, 0.0f))
        .setCount(390)
        .build()
        .rotateDirection(-Math::piQuarter)
        .setCount(1)
        .build()
        .setDirection(Vector3(1.0f, 0.0f, 0.0f))
        .setCount(1)
        .build();

    // последний правый барьер образует внешний угол с самым первым правым барьером
    //rightBarrierBuilder.addOuterCornerAtLastBarrierPosition();
}

void MoonlightRide::makeStreetLights() {
    WorldObjectBuilder builder;
    builder
        .setWorldPrimitiveResultList(_barrierPrimitives)
        .setWorldObjectResultList(_worldObjects)
        .setGroundPrimitives(_groundPrimitives)
        .setOuterCorners(_outerCorners);

    builder
        .setKind(WorldObjectKind::streetLight1)
        .setRotation(-Math::piHalf)
        .setColor(150.0f, Vector3(1.0f))
        .setPosition(Vector3(1.0f, 20.0f, 0.0f))
        .setOffset(Vector3(0.0f, 40.0f, 0.0f))
        .enableCollision(false)
        .setCount(4)
        .build();

    builder
        .setRotation(Math::piHalf)
        .setPosition(Vector3(19.0f, 40.0f, 0.0f))
        .setOffset(Vector3(0.0f, 40.0f, 0.0f))
        .enableCollision(false)
        .setCount(3)
        .build();

    builder
        .setRotation(Math::piHalf)
        .setPosition(Vector3(19.0f, 280.0f, 3.5f))
        .setOffset(Vector3(0.0f, 100.0f, 0.0f))
        .enableCollision(false)
        .setCount(8)
        .build();
}

void MoonlightRide::makeBuildings() {
    WorldObjectBuilder builder;
    builder
        .setWorldPrimitiveResultList(_barrierPrimitives)
        .setWorldObjectResultList(_worldObjects)
        .setGroundPrimitives(_groundPrimitives);

    builder
        .setKind(WorldObjectKind::building1)
        //.setLight(Light(...))
        .setPosition(Vector3(0.0f, 20.0f, 0.0f))
        .setOffset(Vector3(0.0f, 40.0f, 0.0f))
        .setCount(4)
        .build();
}

void MoonlightRide::makeTrees() {
    WorldObjectBuilder builder;
    builder
        .setWorldPrimitiveResultList(_barrierPrimitives)
        .setWorldObjectResultList(_worldObjects)
        .setGroundPrimitives(_groundPrimitives)
        .setOuterCorners(_outerCorners);

    builder
        .setKind(WorldObjectKind::tree1)
        .setPosition(Vector3(300.0f, 620.0f, -18.0f))
        .setOffset(Vector3(0.0f, -42.4f, 0.0f))
        .setRandomRotation()
        .setRandomScale(0.8f, 1.5f)
        .setCount(8)
        .build()
        .setOffset(Vector3(-8.0f, -38.6f, 0.0f))
        .setRandomRotation()
        .setRandomScale(0.8f, 1.5f)
        .setCount(3)
        .build()
        .setOffset(Vector3(4.0f, -40.0f, 0.0f))
        .setRandomRotation()
        .setRandomScale(0.8f, 1.5f)
        .setCount(3)
        .build();

    // длинная прямая
    builder
        .setKind(WorldObjectKind::tree1)
        .setPosition(Vector3(1.0f, 269.2f, 4.0f))
        .setOffset(Vector3(0.0f, 46.4f, 0.0f))
        .enableCollision(false)
        .setRandomRotation()
        .setRandomScale(0.8f, 1.5f)
        .setCount(18)
        .build()
        .setPosition(Vector3(10.0f, 281.0f, 4.0f))
        .setOffset(Vector3(0.0f, 44.6f, 0.0f))
        .setRandomRotation()
        .setRandomScale(0.8f, 1.5f)
        .setCount(18)
        .build();
}

void MoonlightRide::setPlayerPosition() {
    _playerCenter.set(Vector3(10.0f, 10.0f, 1.0f));
    //_playerCenter.set(Vector3(10.0f, 200.0f, 5.0f));
    //_playerCenter.set(Vector3(8.0f, 280.0f, 4.0f));
    //_playerCenter.set(Vector3(10.0f, 1000.0f, 4.0f));
    //_playerCenter.set(Vector3(310.0f, 700.0f, -10.0f));
    //_playerCenter.set(Vector3(300.0f, 10.0f, -8.0f));
    //_playerRotationAngle = Math::pi;
}
