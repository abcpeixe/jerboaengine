#pragma once
#include "core/nodes/node.h"
#include "core/resources/scene.h"
#include "editor/view/windows/scene_window.h"
#include <string>

class MainView : public Node {
public:
  using Node::Node;
  SceneWindow sceneWindow;

  MainView(Scene initialScene)
      : Node("MainView"), currentScene(std::move(initialScene)) {
    selectedNode = currentScene.GetRoot();
  }

  Scene currentScene;
  Node *selectedNode;

  void Draw() override;
};
