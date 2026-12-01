#pragma once

#pragma warning(push)
#pragma warning(disable : 4061)
#include <assimp/material.h>
#pragma warning(pop)

// чтобы не инклудить <assimp/scene.h>
struct aiScene;
struct aiMesh;

#include <lib/FileSystem.h>
#include <lib/di/Resolver.h>
#include <lib/system.h>
#include <render/lib/Model3d.h>
#include <render/lib/Texture.h>
#include <render/lib/TextureLoader.h>

class Model3dLoader : public Object {

    FileSystem& _fileSystem;
    TextureLoader& _textureLoader;
    List<Texture*>* _shareTextures;

public:
    static Model3dLoader* resolve(Resolver& resolver) {
        return new Model3dLoader(
            resolver.resolve<FileSystem>(),
            resolver.resolve<TextureLoader>());
    }

    Model3dLoader(
        FileSystem& fileSystem,
        TextureLoader& textureLoader);

    void setShareTextures(List<Texture*>* shareTextures);
    void load(String& modelFilePath, output Model3d& model3d);

private:
    void loadMeshes(const aiScene& aiScene, output Model3d& model3d);
    void loadTextures(String& modelFilePath, const aiScene& aiScene, output Model3d& model3d);
    TextureWrapMode getTextureWrapMode(aiTextureMapMode mode);
    Texture* findTexture(const aiScene& aiScene, aiMesh& aiMesh, Model3d& model3d);
};
