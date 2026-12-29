#include <model/world/Skidmarks.h>
#include <render/lib/Texture.h>
#include <render/lib/opengl.h>
#include <render/main/SkidmarkRenderer.h>

SkidmarkRenderer::SkidmarkRenderer(
    TextureCollection& textureCollection,
    VAORenderer& vaoRenderer) :
    _skidmarkTexture(textureCollection.skidmark),
    _vaoRenderer(vaoRenderer) {
}

void SkidmarkRenderer::render(SkidmarkShaderProgram& shader, IGameObjectVisibility& objectVisibility) {
    glDepthMask(GL_FALSE);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    shader.useTexture(true);
    _skidmarkTexture.bind(GL_TEXTURE0);
    Collection<WorldSegment*>& visibleSegments = objectVisibility.getVisibleSegments();
    for (int segmentIndex = 0; segmentIndex < visibleSegments.getCount(); segmentIndex++) {
        WorldSegment& worldSegment = *visibleSegments[segmentIndex];
        VisibilityState state = objectVisibility.getSegmentVisibilityState(segmentIndex);
        renderSegmentSkidmarks(shader, objectVisibility, worldSegment, state);
    }
    Texture::unbind();
    glDisable(GL_BLEND);
    glDisable(GL_CULL_FACE);
    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
}

void SkidmarkRenderer::renderSegmentSkidmarks(
    SkidmarkShaderProgram& shader, IGameObjectVisibility& objectVisibility, WorldSegment& worldSegment, VisibilityState state) {
    bool withDetails = state > VisibilityState::shape;
    shader.enableLight(withDetails);
    worldSegment.forEachLeafSegment([&](WorldSegment& leafSegment) {
        Skidmarks& skidmarks = leafSegment.getSkidmarks();
        if (skidmarks.getSkidmarksDataLength() == 0) return;
        if (withDetails) {
            shader.addLights(objectVisibility.getLightsForSegment(leafSegment));
        }
        shader.setMaterial(skidmarks.getMaterial());
        shader.setSkidmarksData(skidmarks.getSkidmarksData(), skidmarks.getSkidmarksDataLength());
        _vaoRenderer.renderTrianglesInstances(SkidmarkShaderProgram::verticesCount, skidmarks.getSkidmarksCount());
    });
}
