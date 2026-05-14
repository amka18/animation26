cmake_minimum_required(VERSION 3.20)

project(tidelands VERSION 1.0.0 DESCRIPTION "Tideland game engine" LANGUAGES CXX C)
message(STATUS "Start build tidelands project")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_COMPILE_WARNING_AS_ERROR OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(TIDELANDS_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(EXTERNAL_DIR ${CMAKE_CURRENT_SOURCE_DIR}/external)
set(ENGINE_DIR ${TIDELANDS_ROOT}/engine)
set(EDITOR_DIR ${TIDELANDS_ROOT}/editor)
set(PROJECTS_DIR ${TIDELANDS_ROOT}/projects)

set(SELECTED_PROJECT sample CACHE STRING "Project to build")
message(STATUS "Selected project: ${SELECTED_PROJECT}")

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/build/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/build/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/build/bin)
set(CMAKE_BUILD_ENGINE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/build/engine)

add_compile_definitions(
  $<$<CONFIG:Debug>:DEBUG_MODE>
  $<$<CONFIG:Release>:RELEASE_MODE>
)

include (cmake/ThirdParty.cmake)

add_subdirectory(engine)
add_subdirectory(editor)
