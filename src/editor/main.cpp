#include "core/runtime/runtime.h"
#include "editor/views/project_manager.h"
#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_sdl3.h"
#include <SDL3/SDL_video.h>
#include <iostream>
#include <memory>
#include <ostream>

int main() {
  std::cout << "Hello jerboa!" << std::endl;

  Runtime runtime;

  Scene mainScene;

  ProjectManager *projectManager = mainScene.root->AddChild(
      std::make_unique<ProjectManager>("ProjectManager"));

  int ret = runtime.Init();
  if (ret == 0) {

    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGuiStyle &style = ImGui::GetStyle();
    ImGui::StyleColorsDark();
    style.FrameRounding = 3.0f;
    style.GrabRounding = 3.0f;

    ImGui_ImplSDL3_InitForOpenGL(runtime.window, runtime.ctx);
    ImGui_ImplOpenGL3_Init(runtime.glsl_version);
    runtime.Start(mainScene, [](const SDL_Event &event) {
      ImGui_ImplSDL3_ProcessEvent(&event);
    });
  }
  runtime.Term();

  std::cout << "Bye jerboa" << std::endl;
  return ret;
}
