#include "editor/view/main_view.h"
#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_sdl3.h"
#include "imgui_internal.h"

void MainView::Draw() {

  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplSDL3_NewFrame();
  ImGui::NewFrame();

  ImGuiViewport *igViewport = ImGui::GetMainViewport();

  ImGuiID dockId = ImGui::GetID("Dockspace");
  if (ImGui::DockBuilderGetNode(dockId) == nullptr) {
    ImGui::DockBuilderAddNode(dockId, ImGuiDockNodeFlags_DockSpace);
    ImGui::DockBuilderSetNodeSize(dockId, igViewport->Size);
    ImGuiID dock_id_main = dockId;
    ImGuiID dock_id_left = 0;

    ImGui::DockBuilderSplitNode(dock_id_main, ImGuiDir_Left, 0.50f,
                                &dock_id_left, &dock_id_main);

    ImGui::DockBuilderDockWindow("Game", dock_id_main);
    ImGui::DockBuilderDockWindow("Code", dock_id_main);
    ImGui::DockBuilderDockWindow("Inspector", dock_id_left);
    ImGui::DockBuilderDockWindow("Scene", dock_id_left);
    ImGui::DockBuilderDockWindow("FileSystem", dock_id_left);
    ImGui::DockBuilderDockWindow("Terminal", dock_id_left);
    ImGui::DockBuilderDockWindow("Project", dock_id_left);
    ImGui::DockBuilderFinish(dockId);
  }
  ImGui::DockSpaceOverViewport(dockId, igViewport,
                               ImGuiDockNodeFlags_PassthruCentralNode);

  ImGui::Begin("Game");
  // aqui dentro chamar a função de desenho de cada "page"
  ImGui::End();

  ImGui::Begin("Code");
  ImGui::End();

  ImGui::Begin("Inspector");
  ImGui::End();

  ImGui::Begin("Scene");
  sceneWindow.DrawWindow(*currentScene.root, selectedNode);
  ImGui::End();

  ImGui::Begin("FileSystem");
  ImGui::End();

  ImGui::Begin("Terminal");
  ImGui::End();

  ImGui::Begin("Project");
  ImGui::End();

  ImGui::Render();
  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
