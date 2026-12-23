#include "core/nodes/node.h"
#include "core/resources/scene.h"
#include "core/runtime/runtime.h"
#include "editor/view/main_view.h"
#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_sdl3.h"
#include <SDL3/SDL_video.h>
#include <memory>
#include <utility>

int main() {
  Runtime runtime;

  Scene gameMainScene;
  Node *player = gameMainScene.root->AddChild(std::make_unique<Node>("Player"));

  Scene editorScene;
  MainView *mainView = editorScene.root->AddChild(
      std::make_unique<MainView>(std::move(gameMainScene)));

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
    runtime.Start(editorScene, [](const SDL_Event &event) {
      ImGui_ImplSDL3_ProcessEvent(&event);
    });
  }
  runtime.Term();
  return ret;
}
