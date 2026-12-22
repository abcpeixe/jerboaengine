#pragma once
#include "core/nodes/node.h"

struct Scene {
  std::unique_ptr<Node> root = std::make_unique<Node>("Root");

  Node *GetRoot() const { return root.get(); }
};
