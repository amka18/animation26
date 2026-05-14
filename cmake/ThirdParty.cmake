include(FetchContent)

#glfw
FetchContent_Declare(
  glfw
  GIT_REPOSITORY https://github.com/glfw/glfw.git
  GIT_TAG        7b6aead
)
FetchContent_MakeAvailable(glfw)

# spdlog
FetchContent_Declare(
  spdlog
  GIT_REPOSITORY https://github.com/gabime/spdlog.git
  GIT_TAG        v1.17.0
)
FetchContent_MakeAvailable(spdlog)

# vulkan
find_package (Vulkan REQUIRED)

# stb lib
FetchContent_Declare(
  std_image
  GIT_REPOSITORY https://github.com/nothings/stb.git
  GIT_TAG        f1c79c0
)
FetchContent_MakeAvailable(std_image)

# imgui
FetchContent_Declare(
  imgui
  GIT_REPOSITORY https://github.com/ocornut/imgui.git
  GIT_TAG        6ded523
)
FetchContent_MakeAvailable(imgui)

  add_library(imgui STATIC
      ${imgui_SOURCE_DIR}/imgui.cpp
      ${imgui_SOURCE_DIR}/imgui_draw.cpp
      ${imgui_SOURCE_DIR}/imgui_tables.cpp
      ${imgui_SOURCE_DIR}/imgui_widgets.cpp
      ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
      ${imgui_SOURCE_DIR}/backends/imgui_impl_vulkan.cpp
  )
  target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR})
  target_link_libraries(imgui 
    PRIVATE 
    Vulkan::Vulkan
    glfw
  )

# assimp
FetchContent_Declare(
  assimp
  GIT_REPOSITORY https://github.com/assimp/assimp.git
  GIT_TAG        e0b5234
)
FetchContent_MakeAvailable(assimp)

# ozz
set(ozz_build_samples OFF)
set(ozz_build_tests OFF)

FetchContent_Declare(
  ozz
  GIT_REPOSITORY https://github.com/guillaumeblanc/ozz-animation.git
  GIT_TAG        6cbdc79
)
FetchContent_MakeAvailable(ozz)