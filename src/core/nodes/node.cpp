#include "node.h"
#include <memory>

void Node::UpdateTree(float delta) {
  Update(delta);

  for (const auto &child : children) {
    child->UpdateTree(delta);
  }
}

void Node::DrawTree() {
  Draw();

  for (const auto &child : children) {
    child->DrawTree();
  }
}
