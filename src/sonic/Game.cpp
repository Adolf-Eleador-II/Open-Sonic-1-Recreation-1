#include "Game.h"
#include "engine/core/game_enviroment/EntityContext.h"
#include "scenes/TitleScreenScene.h"

#define TEX_OBJECTS 0
#define TEX_GHZ_GIMM 1

void Game::loop() {
    while (env_.isRunning()) {
        env_.beginFrame();
        gameLogicLoop();
        drawLoop();
        env_.endFrame();
    }
}

void Game::gameLogicLoop() {
    entityPoolEventLoop_.update();
    sceneDirector_.update();
}

void Game::drawLoop() {
    sceneDirector_.draw();
    entityPoolEventLoop_.draw();
}

int Game::RunGameWithRaylibBackend(const LoadResourcesFunction &loadResFun) {
    RaylibGameEnvironment env;

    Game game(env, env.raylibArtist(), loadResFun);

    game.loop();

    return 0;
}

Game::Game(GameEnvironment &env, RaylibArtist &raylibArtist,
           const LoadResourcesFunction &loadResourcesFun)
    : sceneDirector_(entityPoolEventLoop_.pool(), sceneCtxs_),
      artist_(raylibArtist),
      env_(env), entityPoolEventLoop_(entCtxs_) {
    env.init();

    store_.loadMapping(loadResourcesFun(store_, env));

    sceneDirector_.add(std::make_unique<TitleScreenScene>(store_,artist_,env.textureLoader()));
    sceneDirector_.add(std::make_unique<GameScene>(env, store_,artist_,env.textureLoader()));
}
