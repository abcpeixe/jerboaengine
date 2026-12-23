#include "editor/view/windows/scene_window.h"
#include "imgui.h"

void SceneWindow::DrawWindow(Node &node, Node *&selectedNode) {
  const auto &children = node.GetChildren();
  bool isLeaf = children.empty();

  ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_DefaultOpen |
                             ImGuiTreeNodeFlags_OpenOnArrow |
                             ImGuiTreeNodeFlags_SpanAvailWidth;

  if (isLeaf)
    flags |= ImGuiTreeNodeFlags_Leaf;
  if (selectedNode == &node)
    flags |= ImGuiTreeNodeFlags_Selected;

  bool opened = ImGui::TreeNodeEx(&node, flags, node.name.c_str());

  if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen())
    selectedNode = &node;

  if (opened) {
    for (const auto &child : children)
      DrawWindow(*child, selectedNode);
    ImGui::TreePop();
  }
}
