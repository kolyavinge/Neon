#include <common/constants.h>
#include <lib/calc/Math.h>
#include <render/lib/Model3d.h>

Mesh::Mesh() {
    texture = &Texture::dummy;
    material = Material::empty;
}

void Mesh::prepareEnoughCapacity(int elementsCount, int pointsByElement) {
    vertices.prepareEnoughCapacity(Mesh::verticesDimension * elementsCount * pointsByElement);
    normals.prepareEnoughCapacity(Mesh::verticesDimension * elementsCount * pointsByElement);
    colors.prepareEnoughCapacity(Mesh::verticesDimension * elementsCount * pointsByElement);
    texCoords.prepareEnoughCapacity(2 * elementsCount * pointsByElement);
    faces.prepareEnoughCapacity(6 * elementsCount);
}

void Mesh::addVertex(Vector3 v) {
    vertices.add(v.x);
    vertices.add(v.y);
    vertices.add(v.z);
}

void Mesh::addNormal(Vector3 n) {
    normals.add(n.x);
    normals.add(n.y);
    normals.add(n.z);
}

void Mesh::addColor(float r, float g, float b, float a) {
    colors.add(r);
    colors.add(g);
    colors.add(b);
    colors.add(a);
}

void Mesh::addTexCoord(Vector2 t) {
    texCoords.add(t.x);
    texCoords.add(t.y);
}

void Mesh::addFacesForElement(int elementIndex, int pointsByElement) {
    unsigned int stride = (unsigned int)(elementIndex * pointsByElement);
    faces.add(stride + 0);
    faces.add(stride + 1);
    faces.add(stride + 2);
    faces.add(stride + 0);
    faces.add(stride + 2);
    faces.add(stride + 3);
}

void Mesh::clear() {
    name.clear();
    vertices.clear();
    normals.clear();
    colors.clear();
    texCoords.clear();
    faces.clear();
    texture = &Texture::dummy;
}

void Mesh::applyTransformMatrix4(TransformMatrix4& m) {
    for (int i = 0; i < vertices.getCount(); i += Mesh::verticesDimension) {
        m.mulPoint(output & vertices[i]);
        m.mulVector(output & normals[i]);
    }
}

void Mesh::mergeWith(Mesh& mesh) {
    if (!name.equals(mesh.name)) {
        throw ArgumentException(L"Meshes must have the same name.");
    }
    if (*texture == Texture::dummy && *mesh.texture != Texture::dummy) {
        texture = mesh.texture;
    } else {
        if (texture->getId() != mesh.texture->getId()) {
            throw ArgumentException(L"Textures must be the same in both meshes.");
        }
    }
    int currentVerticesCount = vertices.getCount() / Mesh::verticesDimension;
    vertices.addRange(mesh.vertices);
    normals.addRange(mesh.normals);
    colors.addRange(mesh.colors);
    texCoords.addRange(mesh.texCoords);
    int facesIndexFrom = faces.getCount();
    faces.addRange(mesh.faces);
    int facesIndexTo = faces.getCount();
    faces.forRange(facesIndexFrom, facesIndexTo, [&](unsigned int& x) -> void { x += currentVerticesCount; });
}

Mesh& Model3d::createNewMesh() {
    return _meshes.addNew();
}

Mesh& Model3d::getMesh(int index) {
    return _meshes[index];
}

int Model3d::getMeshesCount() {
    return _meshes.getCount();
}

Texture& Model3d::createNewTexture() {
    Texture* tex = new Texture();
    _textures.add(tex);

    return *tex;
}

void Model3d::addTexture(Texture& texture) {
    _textures.add(&texture);
}

Texture& Model3d::getTexture(int index) {
    return *_textures[index];
}

Collection<Texture*>& Model3d::getTextures() {
    return _textures;
}

int Model3d::getTexturesCount() {
    return _textures.getCount();
}

Measures Model3d::getMeasures() {
    Vector3 min = getMinVertex();
    Vector3 max = getMaxVertex();
    Measures result;
    result.xLength = max.x - min.x;
    result.yLength = max.y - min.y;
    result.zLength = max.z - min.z;

    return result;
}

void Model3d::setMaterial(Material& material) {
    for (int i = 0; i < _meshes.getCount(); i++) {
        _meshes[i].material = material;
    }
}

void Model3d::moveToOrigin(int axis) {
    Vector3 min = getMinVertex();
    if (axis != 0) {
        if ((axis & (int)Axis::x) == 0) min.x = 0.0f;
        if ((axis & (int)Axis::y) == 0) min.y = 0.0f;
        if ((axis & (int)Axis::z) == 0) min.z = 0.0f;
    }
    for (int i = 0; i < _meshes.getCount(); i++) {
        Mesh& mesh = _meshes[i];
        for (int j = 0; j < mesh.vertices.getCount(); j += Mesh::verticesDimension) {
            mesh.vertices[j] -= min.x;
            mesh.vertices[j + 1] -= min.y;
            mesh.vertices[j + 2] -= min.z;
        }
    }
}

void Model3d::moveToCenter(int axis) {
    Vector3 min = getMinVertex();
    Vector3 max = getMaxVertex();
    Vector3 lengthHalf = max;
    lengthHalf.sub(min);
    lengthHalf.div(2.0f);
    Vector3 delta = min;
    delta.add(lengthHalf);
    if (axis != 0) {
        if ((axis & (int)Axis::x) == 0) delta.x = 0.0f;
        if ((axis & (int)Axis::y) == 0) delta.y = 0.0f;
        if ((axis & (int)Axis::z) == 0) delta.z = 0.0f;
    }
    for (int i = 0; i < _meshes.getCount(); i++) {
        Mesh& mesh = _meshes[i];
        for (int j = 0; j < mesh.vertices.getCount(); j += Mesh::verticesDimension) {
            mesh.vertices[j] -= delta.x;
            mesh.vertices[j + 1] -= delta.y;
            mesh.vertices[j + 2] -= delta.z;
        }
    }
}

void Model3d::scale(float value) {
    scaleNonUniform(Vector3(value, value, value));
}

void Model3d::scaleNonUniform(Vector3 value) {
    for (int i = 0; i < _meshes.getCount(); i++) {
        Mesh& mesh = _meshes[i];
        for (int j = 0; j < mesh.vertices.getCount(); j += Mesh::verticesDimension) {
            mesh.vertices[j] *= value.x;
            mesh.vertices[j + 1] *= value.y;
            mesh.vertices[j + 2] *= value.z;
        }
    }
}

void Model3d::rotateByUpAxis180() {
    TransformMatrix4 rotation;
    rotation.rotate(Math::pi, CommonConstants::upAxis);
    applyTransformMatrix4(rotation);
}

void Model3d::applyTransformMatrix4(TransformMatrix4& m) {
    for (int i = 0; i < _meshes.getCount(); i++) {
        _meshes[i].applyTransformMatrix4(m);
    }
}

void Model3d::mergeWith(Model3d& model3d) {
    if (_meshes.getCount() == 0) {
        for (int i = 0; i < model3d._meshes.getCount(); i++) {
            Mesh& mesh = createNewMesh();
            mesh.name = model3d._meshes[i].name;
        }
    }

    if (_meshes.getCount() != model3d._meshes.getCount()) {
        throw ArgumentException(L"Meshes count must be the same in both models.");
    }

    for (int i = 0; i < _meshes.getCount(); i++) {
        _meshes[i].mergeWith(model3d._meshes[i]);
    }

    _textures.addRange(model3d._textures);
}

void Model3d::clear() {
    for (int i = 0; i < _meshes.getCount(); i++) {
        _meshes[i].clear();
    }
    _meshes.clear();
    _textures.clear();
}

int Model3d::getTotalFacesCount() {
    int result = 0;
    for (int i = 0; i < _meshes.getCount(); i++) {
        result += _meshes[i].faces.getCount();
    }

    return result / Mesh::verticesDimension;
}

Vector3 Model3d::getMinVertex() {
    float minX = _meshes[0].vertices[0];
    float minY = _meshes[0].vertices[1];
    float minZ = _meshes[0].vertices[2];
    for (int i = 0; i < _meshes.getCount(); i++) {
        Mesh& mesh = _meshes[i];
        for (int j = 0; j < mesh.vertices.getCount(); j += Mesh::verticesDimension) {
            if (mesh.vertices[j] < minX) minX = mesh.vertices[j];
            if (mesh.vertices[j + 1] < minY) minY = mesh.vertices[j + 1];
            if (mesh.vertices[j + 2] < minZ) minZ = mesh.vertices[j + 2];
        }
    }

    return Vector3(minX, minY, minZ);
}

Vector3 Model3d::getMaxVertex() {
    float maxX = _meshes[0].vertices[0];
    float maxY = _meshes[0].vertices[1];
    float maxZ = _meshes[0].vertices[2];
    for (int i = 0; i < _meshes.getCount(); i++) {
        Mesh& mesh = _meshes[i];
        for (int j = 0; j < mesh.vertices.getCount(); j += Mesh::verticesDimension) {
            if (mesh.vertices[j] > maxX) maxX = mesh.vertices[j];
            if (mesh.vertices[j + 1] > maxY) maxY = mesh.vertices[j + 1];
            if (mesh.vertices[j + 2] > maxZ) maxZ = mesh.vertices[j + 2];
        }
    }

    return Vector3(maxX, maxY, maxZ);
}
