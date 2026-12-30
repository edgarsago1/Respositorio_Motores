#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "../include/Engine/SceneManager.hpp"
#include "../include/Engine/ResourceManager.hpp"
#include "../include/Engine/AudioManager.hpp"
#include "../include/Game/ResourceDemoScene.hpp"
void SDL_LogPlatformInfo(); 

struct AppState
{
    SDL_Renderer *renderer{nullptr};
    SDL_Window *window{nullptr};

    // Temporizador para Delta Time
    Uint64 last_ticks{0};
    ResourceManager resourceManager;
    AudioManager audioManager;
    SceneManager sceneManager;

} appstate;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv)
{
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO))
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error al inicializar SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    // Sugerir a la plataforma una tasa objetivo de 60 FPS
    SDL_SetHint(SDL_HINT_MAIN_CALLBACK_RATE, "60");

    SDL_LogPlatformInfo();

    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;

    if (!SDL_CreateWindowAndRenderer("Práctica 06", 960, 540, SDL_WINDOW_RESIZABLE, &window, &renderer))
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error al crear ventana o renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_Log("Renderer Driver activo: %s", SDL_GetRendererName(renderer));

    ::appstate.window = window;
    ::appstate.renderer = renderer;
    ::appstate.last_ticks = SDL_GetTicks();
    ::appstate.sceneManager.SetWindow(window);
    ::appstate.resourceManager.SetRenderer(renderer);
    ::appstate.sceneManager.SetResourceManager(&::appstate.resourceManager);
    if (!::appstate.audioManager.Init()){
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"Error al inicializar AudioManager: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    ::appstate.sceneManager.SetAudioManager(&::appstate.audioManager);
    ::appstate.sceneManager.ChangeScene(std::make_unique<ResourceDemoScene>(&::appstate.sceneManager, "ResourceDemoScene"));
    ::appstate.sceneManager.ProcessPendingChanges();
    *appstate = &::appstate;
    
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    AppState *app = static_cast<AppState *>(appstate);

    // 1. Medición de Delta Time en segundos
    Uint64 current_ticks = SDL_GetTicks();
    float delta_time = static_cast<float>(current_ticks - app->last_ticks) / 1000.0f;
    app->last_ticks = current_ticks;

    // Evitar saltos de tiempo excesivos si el sistema operativo pausa el proceso
    if (delta_time > 0.05f)
    {
        delta_time = 0.05f;
    }
    //Procesar los cambios de escenas
    app->sceneManager.ProcessPendingChanges();
    app->sceneManager.Update(delta_time);
    app->sceneManager.Render(app->renderer);
    SDL_RenderPresent(app->renderer);
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    AppState *app = static_cast<AppState *>(appstate);
    if (event->type == SDL_EVENT_QUIT )
    {
        return SDL_APP_SUCCESS;
    }
    if (event->type == SDL_EVENT_KEY_DOWN)
            if(event->key.key == SDLK_ESCAPE)
                return SDL_APP_SUCCESS;

    if (app && app->sceneManager.HasScenes()){
        app->sceneManager.HandleEvent(*event);
    }
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    AppState *app = static_cast<AppState *>(appstate);
    if (app)
    {
        app->sceneManager.Clear();
        app->resourceManager.Clear(); // LIBERACIÓN CORRECTA DE RECURSOS
        app->audioManager.Shutdown();
        SDL_DestroyRenderer(app->renderer);
        SDL_DestroyWindow(app->window);
    }
    SDL_Quit();
}

void SDL_LogPlatformInfo()
{
    SDL_Log("Plataforma: %s", SDL_GetPlatform());
    SDL_Log("Cores lógicos de CPU: %d", SDL_GetNumLogicalCPUCores());
    SDL_Log("RAM total: %d MB", SDL_GetSystemRAM());
    SDL_Log("Driver de video: %s", SDL_GetCurrentVideoDriver());
}