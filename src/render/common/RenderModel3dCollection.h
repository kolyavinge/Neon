#pragma once

#include <common/AssetsDirectory.h>
#include <lib/FileSystem.h>
#include <lib/di/Resolver.h>
#include <lib/system.h>
#include <model/vehicle/Wheel.h>
#include <model/world/GameObjectVisibility.h>
#include <model/world/WorldObject.h>
#include <render/lib/Model3d.h>
#include <render/lib/Model3dLoader.h>
#include <render/lib/RenderModel3d.h>
#include <render/lib/RenderModel3dLoader.h>

class RenderModel3dCollection : public Object {

    AssetsDirectory& _assetsDirectory;
    Model3dLoader& _model3dLoader;
    RenderModel3dLoader& _renderModel3dLoader;
    FileSystem& _fileSystem;
    RenderModel3d _vehicleBody;
    Array<RenderModel3d, VehicleConstants::wheelsCount> _vehicleWheels;
    Array2d<RenderModel3d, WorldObjectKind::_count, VisibilityState::_count> _worldObjects;

public:
    static RenderModel3dCollection* resolve(Resolver& resolver) {
        return new RenderModel3dCollection(
            resolver.resolve<AssetsDirectory>(),
            resolver.resolve<Model3dLoader>(),
            resolver.resolve<RenderModel3dLoader>(),
            resolver.resolve<FileSystem>());
    }

    RenderModel3dCollection(
        AssetsDirectory& assetsDirectory,
        Model3dLoader& model3dLoader,
        RenderModel3dLoader& renderModel3dLoader,
        FileSystem& fileSystem);

    void loadAllModels();
    RenderModel3d& getVehicleBody();
    RenderModel3d& getVehicleWheel(WheelPosition position);
    RenderModel3d& getWorldObjectModel(WorldObjectKind kind, VisibilityState state);

private:
    float getWheelRadius(Model3d& wheelModel);
    String getModelNameFrom(WorldObjectKind kind, VisibilityState state);
    void transformModel(WorldObjectKind kind, Model3d& model);
};
