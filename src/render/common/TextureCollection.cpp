#include <render/common/TextureCollection.h>
#include <render/lib/Texture.h>

TextureCollection::TextureCollection(
    AssetsDirectory& assetsDirectory,
    TextureLoader& textureLoader) :
    _assetsDirectory(assetsDirectory),
    _textureLoader(textureLoader) {
}

void TextureCollection::loadAllTextures() {
    Texture::initDummy();

    String texturesDirectory = _assetsDirectory.getTextures();

    auto loadWorldPrimitiveTextures = [&](const wchar_t* fileName, WorldPrimitiveKind kind) {
        String texturePath = texturesDirectory;
        texturePath.append(fileName);
        _textureLoader.loadTexture(texturePath, TextureWrapMode::clampToEdge, TextureWrapMode::clampToEdge, output _worldPrimitiveTextures[(int)kind]);
    };

    loadWorldPrimitiveTextures(L"asphalt1.png", WorldPrimitiveKind::asphalt1);
    loadWorldPrimitiveTextures(L"asphalt2.png", WorldPrimitiveKind::asphalt2);
    loadWorldPrimitiveTextures(L"asphalt3.png", WorldPrimitiveKind::asphalt3);

    String texturePath = texturesDirectory;
    texturePath.append(L"skidmark.png");
    _textureLoader.loadTexture(texturePath, TextureWrapMode::clampToEdge, TextureWrapMode::clampToEdge, output skidmark);
}

Texture& TextureCollection::getByWorldPrimitiveKind(WorldPrimitiveKind kind) {
    if (kind == WorldPrimitiveKind::asphalt1 ||
        kind == WorldPrimitiveKind::asphalt2 ||
        kind == WorldPrimitiveKind::asphalt3) {
        return _worldPrimitiveTextures[(int)kind];
    } else {
        throw ArgumentException(L"This function works only with ground primitives.");
    }
}
