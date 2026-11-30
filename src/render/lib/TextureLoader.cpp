#include <render/lib/TextureLoader.h>
#include <soil/SOIL.h>

TextureLoader::TextureLoader(
    FileSystem& fileSystem) :
    _fileSystem(fileSystem) {
}

void TextureLoader::loadTexture(String& filePath, TextureWrapMode wrapModeS, TextureWrapMode wrapModeT, output Texture& texture) {
    char filePathBuf[1024];
    filePath.getCharPointer(filePathBuf, 1024);
    unsigned int textureId = SOIL_load_OGL_texture
    (
        filePathBuf,
        SOIL_LOAD_AUTO,
        SOIL_CREATE_NEW_ID,
        SOIL_FLAG_INVERT_Y
    );
    GLint width, height;
    glBindTexture(GL_TEXTURE_2D, textureId);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glGenerateMipmap(GL_TEXTURE_2D);
    GLint wrapParamS = getGLTextureWrapParam(wrapModeS);
    GLint wrapParamT = getGLTextureWrapParam(wrapModeT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapParamS);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapParamT);
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &width);
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &height);
    glBindTexture(GL_TEXTURE_2D, 0);
    texture.init(textureId, width, height);
}

GLint TextureLoader::getGLTextureWrapParam(TextureWrapMode wrapKind) {
    switch (wrapKind) {
        case TextureWrapMode::repeat: return GL_REPEAT;
        case TextureWrapMode::mirrorRepeat: return GL_MIRRORED_REPEAT;
        case TextureWrapMode::clampToEdge: return GL_CLAMP_TO_EDGE;
        case TextureWrapMode::clampToBorder: return GL_CLAMP_TO_BORDER;
        default: return GL_REPEAT;
    }
}
