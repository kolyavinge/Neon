#pragma once

#include <lib/calc/UnitConverter.h>
#include <lib/calc/Vector3.h>

// TODO соединить все константы в один класс Constants

class CommonConstants {

public:
    inline static const char* title = "Neon";
    inline static const float screenAspect = 16.0f / 9.0f;
    inline static const int screenWidth = 1000;
    inline static const int screenHeight = (int)((float)screenWidth / screenAspect);
    inline static const float modelFrameRate = 60.0f;
    inline static const float renderFrameRate = 30.0f;
    inline static const float modelDeltaTimeSec = 1.0f / modelFrameRate;
    inline static const float renderDeltaTimeSec = 1.0f / renderFrameRate;
    inline static Vector3 axisOrigin = Vector3(0.0f, 0.0f, 0.0f);
    inline static Vector3 leftAxis = Vector3(-1.0f, 0.0f, 0.0f);
    inline static Vector3 rightAxis = Vector3(1.0f, 0.0f, 0.0f);
    inline static Vector3 frontAxis = Vector3(0.0f, 1.0f, 0.0f);
    inline static Vector3 upAxis = Vector3(0.0f, 0.0f, 1.0f);
    inline static Vector3 downAxis = Vector3(0.0f, 0.0f, -1.0f);
    inline static const float gravityAccel = 9.81f;
    inline static Vector3 gravityVector = Vector3(0.0f, 0.0f, -gravityAccel);
    inline static const float verticalFieldOfViewDegrees = 45.0f;
    inline static const float verticalFieldOfView = UnitConverter::degreesToRadians(verticalFieldOfViewDegrees);
    inline static const float minPerspectiveDepth = 0.1f; // при меньшем значении возможен z-fighting
    inline static const float maxPerspectiveDepth = 1000.0f;
};

class GameConstants {

public:
    inline static const int maxVehiclesCount = 2;
    inline static const int maxWorldObjectsCountInSegment = 1000;
    inline static const float cameraViewSwitchTimeSec = 0.2f; // это значение должно быть меньше cameraRearViewMinDelaySec
    inline static const float cameraRearViewMinDelaySec = 0.5f;
    inline static const float cameraRearViewChangeMinVelocitySquared = 0.1f;
    inline static const int maxWheelSmokeParticlesCount = 1000;
    inline static const int wheelSmokeRateParticlesCount = 100;
    inline static const float wheelSmokeParticleLifetime = 2.0f;
};

class VehicleConstants {

public:
    inline static const int wheelsCount = 4;
    inline static const int oneAxleWheelsCount = 2;
    inline static const float lockedWheelSlipRatio = 1.0f;
    inline static const float linearVelocityEps = 0.1f;
    inline static const float angularVelocityEps = UnitConverter::degreesToRadians(2.0f);
    inline static const float slipAngleEps = UnitConverter::degreesToRadians(0.1f);
};
