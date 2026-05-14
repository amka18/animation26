file(GLOB 
    PUBLIC_FILES
    public/*.hpp
)

file(GLOB 
    PRIVATE_FILES
    private/*.cpp
    private/*.hpp
)

add_executable(Editor)

target_sources(Editor
	PRIVATE ${PUBLIC_FILES}
	PRIVATE ${PRIVATE_FILES}
)

target_include_directories(Editor
	PUBLIC public
	PUBLIC ${std_image_SOURCE_DIR}
	PUBLIC ${ozz_SOURCE_DIR}/include
	PRIVATE private
)

target_link_libraries(Editor 
	PRIVATE
	Core
	glfw
	imgui
	spdlog
	RenderSystem
	ImGuiModule
	SceneManager
	AnimationSystem
	assimp
    ozz_base
	ozz_animation_offline
)

target_precompile_headers(Editor PRIVATE
    <iostream>
	<cassert>
	<string>
	<vector>
)