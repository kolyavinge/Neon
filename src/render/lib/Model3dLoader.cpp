#pragma warning(push)
#pragma warning(disable : 4061 4365 4018)
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#pragma warning(pop)

#include <lib/Path.h>
#include <render/lib/Model3dLoader.h>

Model3dLoader::Model3dLoader(
    FileSystem& fileSystem,
    TextureLoader& textureLoader) :
    _fileSystem(fileSystem),
    _textureLoader(textureLoader) {
    _shareTextures = nullptr;
}

void Model3dLoader::setShareTextures(List<Texture*>* shareTextures) {
    _shareTextures = shareTextures;
}

void Model3dLoader::load(String& modelFilePath, output Model3d& model3d) {
    Assimp::Importer importer;
    char filePath[1024] = {};
    modelFilePath.getCharPointer(filePath, 1024);
    // флаг aiProcess_Triangulate использовать не нужно
    // все модели должны быть уже преобразованы соответствующим образом
    const aiScene& aiScene = *importer.ReadFile(filePath, 0);
    loadTextures(modelFilePath, aiScene, output model3d);
    loadMeshes(aiScene, output model3d);
}

void Model3dLoader::loadMeshes(const aiScene& aiScene, output Model3d& model3d) {
    for (int meshIndex = 0; meshIndex < (int)aiScene.mNumMeshes; meshIndex++) {
        aiMesh& aiMesh = *aiScene.mMeshes[meshIndex];
        aiMaterial* aiMaterial = aiScene.mMaterials[aiMesh.mMaterialIndex];
        aiColor4D diffuseColor;
        Mesh& mesh = model3d.createNewMesh();
        mesh.name = String(aiMesh.mName.C_Str());
        mesh.vertices.prepareEnoughCapacity(Mesh::verticesDimension * (int)aiMesh.mNumVertices);
        mesh.normals.prepareEnoughCapacity(Mesh::verticesDimension * (int)aiMesh.mNumVertices);
        bool loadTexture = false, loadColor = false;
        // текстура приоритетнее чем цвет
        if (model3d.getTexturesCount() > 0) {
            mesh.texCoords.prepareEnoughCapacity(2 * (int)aiMesh.mNumVertices);
            mesh.texture = findTexture(aiScene, aiMesh, model3d);
            loadTexture = true;
        } else if (aiGetMaterialColor(aiMaterial, AI_MATKEY_COLOR_DIFFUSE, output & diffuseColor) == AI_SUCCESS) {
            mesh.colors.prepareEnoughCapacity(4 * (int)aiMesh.mNumVertices);
            loadColor = true;
        }
        for (int aiVertexIndex = 0; aiVertexIndex < (int)aiMesh.mNumVertices; aiVertexIndex++) {
            mesh.vertices.add(aiMesh.mVertices[aiVertexIndex].x);
            mesh.vertices.add(aiMesh.mVertices[aiVertexIndex].y);
            mesh.vertices.add(aiMesh.mVertices[aiVertexIndex].z);
            mesh.normals.add(aiMesh.mNormals[aiVertexIndex].x);
            mesh.normals.add(aiMesh.mNormals[aiVertexIndex].y);
            mesh.normals.add(aiMesh.mNormals[aiVertexIndex].z);
            if (loadTexture) {
                mesh.texCoords.add(aiMesh.mTextureCoords[0][aiVertexIndex].x);
                mesh.texCoords.add(aiMesh.mTextureCoords[0][aiVertexIndex].y);
            } else if (loadColor) {
                mesh.colors.add(diffuseColor.r);
                mesh.colors.add(diffuseColor.g);
                mesh.colors.add(diffuseColor.b);
                mesh.colors.add(diffuseColor.a);
            }
        }
        mesh.faces.prepareEnoughCapacity(Mesh::verticesDimension * (int)aiMesh.mNumFaces);
        for (int aiFaceIndex = 0; aiFaceIndex < (int)aiMesh.mNumFaces; aiFaceIndex++) {
            aiFace& face = aiMesh.mFaces[aiFaceIndex];
            if (face.mNumIndices == 3) {
                mesh.faces.add(face.mIndices[0]);
                mesh.faces.add(face.mIndices[1]);
                mesh.faces.add(face.mIndices[2]);
            } else if (face.mNumIndices == 2) {
                // это для моделей с низкой детализацией (shape)
                mesh.faces.add(face.mIndices[0]);
                mesh.faces.add(face.mIndices[1]);
                mesh.faces.add(face.mIndices[1]);
            } else {
                Assert::fail();
            }
        }
    }
}

void Model3dLoader::loadTextures(String& modelFilePath, const aiScene& aiScene, output Model3d& model3d) {
    String modelDirectoryPath = Path::getDirectoryPath(modelFilePath);
    for (unsigned int i = 0; i < aiScene.mNumMaterials; i++) {
        aiMaterial* material = aiScene.mMaterials[i];
        if (material->GetTextureCount(aiTextureType_DIFFUSE) == 0) continue;
        aiString texturePath;
        aiTextureMapMode mapMode[2] = { aiTextureMapMode_Wrap, aiTextureMapMode_Wrap };
        if (material->GetTexture(aiTextureType_DIFFUSE, 0, output & texturePath, nullptr, nullptr, nullptr, nullptr, mapMode) != AI_SUCCESS) {
            continue;
        }
        String texturePathStr = texturePath.C_Str();
        // ищим текстуру среди уже загруженных
        Texture** findedTexture = nullptr;
        if (_shareTextures != nullptr &&
            _shareTextures->find([&](Texture*& t) { return t->getName().equals(texturePathStr); }, output findedTexture)) {
            model3d.addTexture(**findedTexture);
            continue;
        }
        // не нашли - грузим новую
        String fullTextureFileName = modelDirectoryPath;
        fullTextureFileName.append(L"\\");
        fullTextureFileName.append(texturePath.C_Str());
        TextureWrapMode wrapS = getTextureWrapMode(mapMode[0]);
        TextureWrapMode wrapT = getTextureWrapMode(mapMode[1]);
        Texture& newTexture = model3d.createNewTexture();
        _textureLoader.loadTexture(fullTextureFileName, wrapS, wrapT, output newTexture);
        newTexture.setName(texturePathStr);
        if (_shareTextures != nullptr) {
            _shareTextures->add(&newTexture);
        }
    }
}

TextureWrapMode Model3dLoader::getTextureWrapMode(aiTextureMapMode mode) {
    switch (mode) {
        case aiTextureMapMode_Wrap: return TextureWrapMode::repeat;
        case aiTextureMapMode_Clamp: return TextureWrapMode::clampToEdge;
        case aiTextureMapMode_Mirror: return TextureWrapMode::mirrorRepeat;
        case aiTextureMapMode_Decal: return TextureWrapMode::clampToBorder;
        case _aiTextureMapMode_Force32Bit:
        default: return TextureWrapMode::repeat;
    }
}

Texture* Model3dLoader::findTexture(const aiScene& aiScene, aiMesh& aiMesh, Model3d& model3d) {
    aiMaterial* material = aiScene.mMaterials[aiMesh.mMaterialIndex];
    if (material->GetTextureCount(aiTextureType_DIFFUSE) > 0) {
        aiString texturePath;
        if (material->GetTexture(aiTextureType_DIFFUSE, 0, output & texturePath) == AI_SUCCESS) {
            Texture** findedTexture = nullptr;
            String texturePathStr = texturePath.C_Str();
            if (model3d.getTextures().find([&](Texture*& t) { return t->getName().equals(texturePathStr); }, output findedTexture)) {
                return *findedTexture;
            }
        }
    }
    throw ArgumentException(L"Cannot find a mesh texture.");
}
