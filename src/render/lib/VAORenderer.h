#pragma once

#include <lib/system.h>
#include <render/lib/VAO.h>
#include <render/lib/opengl.h>

class VAORenderer : public Object {

    GLuint _emptyVAOId;
    VAO _screenQuad;

public:
    VAORenderer();
    void init();
    void render(VAO& vao);
    void renderInstances(VAO& vao, int instancesCount);
    void renderScreenQuad();
    void renderTrianglesInstances(int elementsCount, int instancesCount);

private:
    void initScreenQuad();
};
