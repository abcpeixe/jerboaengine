#pragma once
#include "core/nodes/node.h"
#include <string>

class ProjectManager : public Node {
public:
  using Node::Node;
  void Draw() override;
  std::string windowText = "- Project Manager -";
};
