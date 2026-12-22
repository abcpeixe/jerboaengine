#pragma once

#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
class Runtime {
public:
  SDL_Window *window;
  SDL_Renderer *renderer;

  int Init();
  void Term();
  void Start();
};
