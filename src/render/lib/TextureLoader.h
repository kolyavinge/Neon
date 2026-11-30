#pragma once

#include <lib/FileSystem.h>
#include <lib/di/Resolver.h>
#include <lib/system.h>
#include <render/lib/Texture.h>

enum class TextureWrapMode {
    repeat,
    mirrorRepeat,
    clampToEdge,
    clampToBorder,
};

class TextureLoader : public Object {

    FileSystem& _fileSystem;

public:
    static TextureLoader* resolve(Resolver& resolver) {
        return new TextureLoader(
            resolver.resolve<FileSystem>());
    }

    TextureLoader(
        FileSystem& fileSystem);

    void loadTexture(String& filePath, TextureWrapMode wrapModeS, TextureWrapMode wrapModeT, output Texture& texture);

private:
    GLint getGLTextureWrapParam(TextureWrapMode wrapKind);
};
