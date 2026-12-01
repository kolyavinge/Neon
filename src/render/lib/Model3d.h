#pragma once

#include <lib/calc/TransformMatrix4.h>
#include <lib/calc/Vector2.h>
#include <lib/calc/Vector3.h>
#include <lib/system.h>
#include <model/common/common.h>
#include <render/lib/Material.h>
#include <render/lib/Texture.h>

class Mesh : public Object {

public:
    inline static const int verticesDimension = 3;

    String name;
    List<float> vertices;
    List<float> normals;
    List<float> colors;
    List<float> texCoords;
    List<unsigned int> faces;
    Texture* texture;
    Material material;

    Mesh();
    void prepareEnoughCapacity(int elementsCount, int pointsByElement);
    void addVertex(Vector3 v);
    void addNormal(Vector3 n);
    void addColor(float r, float g, float b, float a);
    void addTexCoord(Vector2 t);
    void addFacesForElement(int elementIndex, int pointsByElement);
    void clear();
    void applyTransformMatrix4(TransformMatrix4& m);
    void mergeWith(Mesh& mesh);
};

class Model3d : public Object {

    List<Mesh> _meshes;
    // текстуры хранятся как указатели, чтобы их проще было передать в RenderModel3d
    // и не вызывать их деструкторы в этом классе
    List<Texture*> _textures;

public:
    enum class Axis {
        x = 1,
        y = 2,
        z = 4
    };

    Mesh& createNewMesh();
    Mesh& getMesh(int index);
    int getMeshesCount();
    Texture& createNewTexture();
    void addTexture(Texture& texture);
    Texture& getTexture(int index);
    Collection<Texture*>& getTextures();
    int getTexturesCount();
    Measures getMeasures();
    void setMaterial(Material& material);
    void moveToOrigin(int axis = 0);
    void moveToCenter(int axis = 0);
    void scale(float value);
    void scaleNonUniform(Vector3 value); // стараться использовать по минимуму из-за последующих проблем с нормалями
    void rotateByUpAxis180();
    void applyTransformMatrix4(TransformMatrix4& m);
    void mergeWith(Model3d& model3d);
    void clear();
    int getTotalFacesCount();

private:
    Vector3 getMinVertex();
    Vector3 getMaxVertex();
};
