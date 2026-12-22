#include "SDL3/SDL_error.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_keycode.h"
#include "SDL3/SDL_log.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_stdinc.h"
#include "SDL3/SDL_timer.h"
#include "SDL3/SDL_video.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>
#include <ostream>

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

static int Init() {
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

static void Term() {
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}

static void Start() {
  SDL_Event event;
  bool running = true;

  SDL_FRect mouseRect;
  mouseRect.x = mouseRect.y = -1000;
  mouseRect.w = mouseRect.h = 50;

  while (running) {
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
      case SDL_EVENT_QUIT:
        running = false;
        break;
      case SDL_EVENT_KEY_DOWN:
        if (event.key.key == SDLK_ESCAPE) {
          running = false;
        }
      case SDL_EVENT_MOUSE_MOTION:
        mouseRect.x = event.motion.x - (mouseRect.w / 2.0f);
        mouseRect.y = event.motion.y - (mouseRect.h / 2.0f);
        break;
      }
    }
    float sineWave = SDL_sinf((((float)(SDL_GetTicks() % 3000)) / 3000.0f) *
                              2.0f * SDL_PI_F);
    Uint8 r = (Uint8)(sineWave * 127.0f) + 127;
    SDL_SetRenderDrawColor(renderer, r, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &mouseRect);
    SDL_RenderPresent(renderer);
  }
}

int main() {
  std::cout << "Hello jerboa!" << std::endl;

  int ret = Init();
  if (ret == 0) {
    Start();
  }
  Term();

  std::cout << "Bye jerboa" << std::endl;
  return ret;
}
