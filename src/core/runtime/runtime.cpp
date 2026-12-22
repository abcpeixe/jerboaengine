#include "core/runtime/runtime.h"
#include "SDL3/SDL_error.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_log.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"
#include "core/resources/scene.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_stdinc.h>
#include <glad/gl.h>

int Runtime::Init() {

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);

  SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
  SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
  SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);

  int ret = SDL_Init(SDL_INIT_VIDEO);
  if (ret < 0) {
    SDL_Log("SDL_Init() Error: %s", SDL_GetError());
    return -1;
  }
  window = SDL_CreateWindow("HelloJerboa", 640, 480,
                            SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
  if (!window) {
    SDL_Log("SDL_CreateWindow() Error: %s", SDL_GetError());
    return -1;
  }

  renderer = SDL_CreateRenderer(window, NULL);
  if (!renderer) {
    SDL_Log("SDL_CreateRenderer() Error: %s", SDL_GetError());
    return -1;
  }

  ctx = SDL_GL_CreateContext(window);

  if (!ctx) {
    SDL_Log("OpenGL context error: %s", SDL_GetError());
    return -1;
  }

  SDL_GL_MakeCurrent(window, ctx);

  if (!gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress)) {
    SDL_Log("Failed to initialize GLAD");
    return -1;
  }

  return 0;
}

void Runtime::Term() {
  SDL_GL_DestroyContext(ctx);
  SDL_DestroyWindow(window);
  SDL_Quit();
}

Uint64 last_counter = SDL_GetPerformanceCounter();
const Uint64 freq = SDL_GetPerformanceFrequency();

void Runtime::Start(Scene &mainScene, EventCallback callback) {
  SDL_Event event;
  bool running = true;

  while (running) {
    while (SDL_PollEvent(&event)) {
      if (callback) {
        callback(event);
      };

      switch (event.type) {
      case SDL_EVENT_QUIT:
        running = false;
        break;
      }

      Uint64 now = SDL_GetPerformanceCounter();
      double delta = (double)(now - last_counter) / (double)freq;
      last_counter = now;

      if (delta > 0.05) {
        delta = 0.05;
      }

      mainScene.root->UpdateTree(delta);
      glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
      mainScene.root->DrawTree();
      SDL_GL_SwapWindow(window);
    }
  }
}
