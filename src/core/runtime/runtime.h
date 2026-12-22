#pragma once

#include "core/resources/scene.h"
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <functional>
class Runtime {
public:
  using EventCallback = std::function<void(const SDL_Event &)>;

  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_GLContext ctx;
  const char *glsl_version = nullptr;

  int Init();
  void Term();
  void Start(Scene &mainScene, EventCallback callback = {});
};
