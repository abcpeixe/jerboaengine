#include "core/runtime/runtime.h"
#include "SDL3/SDL_error.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_log.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int Runtime::Init() {
  int ret = SDL_Init(SDL_INIT_VIDEO);
  if (ret < 0) {
    SDL_Log("SDL_Init() Error: %s", SDL_GetError());
    return -1;
  }
  window = SDL_CreateWindow("HelloJerboa", 640, 480, 0);
  if (!window) {
    SDL_Log("SDL_CreateWindow() Error: %s", SDL_GetError());
    return -1;
  }

  renderer = SDL_CreateRenderer(window, NULL);
  if (!renderer) {
    SDL_Log("SDL_CreateRenderer() Error: %s", SDL_GetError());
    return -1;
  }

  return 0;
}

void Runtime::Term() {
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}

void Runtime::Start() {
  SDL_Event event;
  bool running = true;

  while (running) {
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
      case SDL_EVENT_QUIT:
        running = false;
        break;
      }
      SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
      SDL_RenderClear(renderer);
      SDL_RenderPresent(renderer);
    }
  }
}
