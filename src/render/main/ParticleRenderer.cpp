#include <model/common/Particles.h>
#include <render/lib/opengl.h>
#include <render/main/ParticleRenderer.h>

ParticleRenderer::ParticleRenderer(
    VAORenderer& vaoRenderer) :
    _vaoRenderer(vaoRenderer) {
}

void ParticleRenderer::render(ParticleShaderProgram& shader, IGameObjectVisibility& objectVisibility) {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    Collection<WorldSegment*>& visibleSegments = objectVisibility.getVisibleSegments();
    for (int segmentIndex = 0; segmentIndex < visibleSegments.getCount(); segmentIndex++) {
        WorldSegment& worldSegment = *visibleSegments[segmentIndex];
        VisibilityState state = objectVisibility.getSegmentVisibilityState(segmentIndex);
        renderSegmentParticles(shader, objectVisibility, worldSegment, state);
    }
    glDisable(GL_BLEND);
    glDisable(GL_CULL_FACE);
    glDisable(GL_DEPTH_TEST);
}

void ParticleRenderer::renderSegmentParticles(
    ParticleShaderProgram& shader, IGameObjectVisibility& objectVisibility, WorldSegment& worldSegment, VisibilityState state) {
    bool withDetails = state > VisibilityState::shape;
    shader.enableLight(withDetails);
    Collection<WorldSegment*>& segmentsWithParticles = worldSegment.getChildSegmentsWithParticles();
    if (segmentsWithParticles.getCount() > 0) {
        for (int i = 0; i < segmentsWithParticles.getCount(); i++) {
            renderParticles(shader, objectVisibility, *segmentsWithParticles[i], withDetails);
        }
    } else {
        renderParticles(shader, objectVisibility, worldSegment, withDetails);
    }
}

void ParticleRenderer::renderParticles(
    ParticleShaderProgram& shader, IGameObjectVisibility& objectVisibility, WorldSegment& worldSegment, bool withDetails) {
    Particles& wheelSmoke = worldSegment.getWheelSmokeParticles();
    //Particles& sparks = worldSegment.getSparksParticles();
    if (!wheelSmoke.anyActiveParticles() /* && !sparks.anyActiveParticles() */) return;
    if (withDetails) {
        //shader.addLights(objectVisibility.getLightsForSegment(worldSegment));
    }
    if (wheelSmoke.anyActiveParticles()) {
        int rangeLength = wheelSmoke.getActiveParticlesRangeLength();
        shader.setParticleLifetimes(wheelSmoke.getActiveLifetimesRangeFrom(), rangeLength);
        shader.setParticlePositions(wheelSmoke.getActivePositionsRangeFrom(), 3 * rangeLength);
        _vaoRenderer.renderScreenQuadInstances(rangeLength);
    }
    //if (sparks.anyActiveParticles() && withDetails) {
    //}
}
