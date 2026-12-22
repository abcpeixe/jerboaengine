cmake_minimum_required(VERSION 3.20)
project(jerboaengine VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

include(FetchContent)

option(EDITOR "Will compile the editor executable" OFF)

if(EDITOR)
  fetchcontent_declare(
  imgui
  GIT_REPOSITORY https://github.com/ocornut/imgui.git
  GIT_TAG docking
  GIT_SHALLOW TRUE
)

  fetchcontent_declare(
  nfd
  GIT_REPOSITORY https://github.com/btzy/nativefiledialog-extended.git
  GIT_TAG master
  GIT_SHALLOW TRUE
  GIT_SUBMODULES_RECURSE TRUE
  )
endif()

fetchcontent_declare(
  json
  URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

fetchcontent_declare(
  SDL3
  GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
  GIT_TAG release-3.2.18
  GIT_SHALLOW TRUE
)

fetchcontent_declare(
  glm
  GIT_REPOSITORY https://github.com/g-truc/glm.git
  GIT_TAG 1.0.2
)

fetchcontent_declare(
  glad
  GIT_REPOSITORY https://github.com/Davidde/glad.git
  GIT_TAG v2.0.8
)

fetchcontent_makeavailable(json SDL3 glm glad)

if(EDITOR)
  fetchcontent_makeavailable(imgui nfd)

  add_library(imgui STATIC
${imgui_SOURCE_DIR}/imgui.cpp
${imgui_SOURCE_DIR}/imgui_demo.cpp
${imgui_SOURCE_DIR}/imgui_draw.cpp
${imgui_SOURCE_DIR}/imgui_tables.cpp
${imgui_SOURCE_DIR}/imgui_widgets.cpp
${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
${imgui_SOURCE_DIR}/backends/imgui_impl_sdlrenderer3.cpp
${imgui_SOURCE_DIR}/misc/cpp/imgui_stdlib.cpp
)

  target_include_directories(imgui PUBLIC
  ${imgui_SOURCE_DIR}
  ${imgui_SOURCE_DIR}/backends
  ${imgui_SOURCE_DIR}/misc/cpp
  )

  target_link_libraries(imgui PUBLIC SDL3::SDL3)

endif()

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)

if(NOT EDITOR)
  list(FILTER SOURCES EXCLUDE REGEX "/editor/")
endif()

if(EDITOR)
  add_executable(${PROJECT_NAME} ${SOURCES})
endif()

if(NOT EDITOR)
  add_library(${PROJECT_NAME} STATIC ${SOURCES})
endif()

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
if(EDITOR)

  target_link_libraries(${PROJECT_NAME} PRIVATE
imgui nfd
)

endif()

find_package(OpenGL REQUIRED)

target_link_libraries(${PROJECT_NAME} PRIVATE
nlohmann_json::nlohmann_json
SDL3::SDL3
glm::glm
OpenGL::GL
)

option(ENABLE_SANITIZERS "Enable AddressSanitizer and UBSan" OFF)

if(ENABLE_SANITIZERS)
  if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
            -g
        )

    target_link_options(${PROJECT_NAME} PRIVATE
            -fsanitize=address,undefined
        )
  endif()
endif()
