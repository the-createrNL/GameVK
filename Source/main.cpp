#include <Common/GameVK.Common.h>

#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#define TRY_CATCH_BEGIN try {

#define TRY_CATCH_END                                      \
    } catch (const vk::SystemError& error) {               \
        spdlog::error("vk error: {}", error.what());       \
    } catch (const std::exception& error) {                \
        spdlog::error("error: {}", error.what());          \
    }                                                      \

import GameVK.Engine03;

GameVK::Vulkan03Engine* engine_ptr = nullptr;

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]) {
    GameVK::Vulkan03Engine* engine = new GameVK::Vulkan03Engine{};
    GameVK::loaded_engine = engine;
    engine_ptr = engine;

    spdlog::set_level(spdlog::level::trace);

    TRY_CATCH_BEGIN
        engine->Initialize();
    TRY_CATCH_END

    
    *appstate = engine;
    return SDL_APP_CONTINUE;
}

// Appelée pour chaque événement
SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
    GameVK::Vulkan03Engine* engine = static_cast<GameVK::Vulkan03Engine*>(appstate);

    TRY_CATCH_BEGIN
        if (engine->ProcessEvent(*event)) return SDL_APP_SUCCESS;
    TRY_CATCH_END

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate) {
    GameVK::Vulkan03Engine* engine = static_cast<GameVK::Vulkan03Engine*>(appstate);

    TRY_CATCH_BEGIN
        engine->Update();
    TRY_CATCH_END

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult result) {
    GameVK::Vulkan03Engine* engine = static_cast<GameVK::Vulkan03Engine*>(appstate);
    GameVK::loaded_engine = nullptr;

    TRY_CATCH_BEGIN
        engine->Quit(); 
    TRY_CATCH_END

    if (engine) delete engine;
}
