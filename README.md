# jerboaengine

## tasks
1. (editor/main) create an initial working window with sdl3 [X]
2. (core/runtime/runtime) organize the window part and turn it into the runtime (for now, responsible just for initializing and killing a game window) [X]
3. (core/nodes/node, core/resources/scene) create nodes and scene [X]
4. (editor/views, editor/main) create custom nodes that represent the editor pages (start page, project manager, editor, ...) and build a hardcoded scene with them inside main.cpp
4. (core/runtime) make runtime update the scene tree
5. (core/resources/resource, core/resources/resource_saver) create resources and their save/load system (json), each resource implements what will be saved
6. (core/resources/scene) scene now inherits resource, implement scene to json saving
