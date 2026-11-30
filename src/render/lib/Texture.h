#pragma once

#include <lib/system.h>
#include <render/lib/opengl.h>

class Texture : public Object {

    String _name;
    GLuint _id;
    GLint _width;
    GLint _height;

public:
    // пустышка с одним пикселем, для случаев когда шейдер ждет текстуру на вход,
    // но по факту она не нужна и не используется
    // без этой заглушки gl будет ругаться
    static Texture dummy;
    static void initDummy();

    DENY_COPYING(Texture); // классы использующие ресурсы opengl запрещены к копированию
    Texture();
    ~Texture();
    void init(GLuint id, GLint width, GLint height);
    String& getName();
    void setName(String name);
    GLuint getId();
    GLint getWidth();
    GLint getHeight();
    void bind(GLenum textureIndex);
    static void unbind();
};
