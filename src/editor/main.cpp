#include "core/runtime/runtime.h"
#include <iostream>
#include <ostream>

int main() {
  std::cout << "Hello jerboa!" << std::endl;

  Runtime runtime;

  int ret = runtime.Init();
  if (ret == 0) {
    runtime.Start();
  }
  runtime.Term();

  std::cout << "Bye jerboa" << std::endl;
  return ret;
}
