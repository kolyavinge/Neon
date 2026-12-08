#pragma once

#include <debug/RenderDebuger.h>
#include <lib/di/Resolver.h>
#include <render/main/MainSceneRenderer.h>
#include <render/ui/ScreenRenderer.h>
#include <ui/RaceScreen.h>

class RaceScreenRenderer : public ScreenRenderer {

    RaceScreen* _screen;
    MainSceneRenderer& _mainSceneRenderer;
    RenderDebuger& _renderDebuger;

public:
    static RaceScreenRenderer* resolve(Resolver& resolver) {
        return new RaceScreenRenderer(
            resolver.resolve<MainSceneRenderer>(),
            resolver.resolve<RenderDebuger>());
    }

    RaceScreenRenderer(
        MainSceneRenderer& mainSceneRenderer,
        RenderDebuger& renderDebuger);

    void setScreen(RaceScreen& screen);
    void render();
};
