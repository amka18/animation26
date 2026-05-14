file(GLOB 
    PUBLIC_FILES
	public/*.hpp
)

file(GLOB 
    PRIVATE_FILES
	private/*.cpp
    private/*.hpp
)

include(GenerateExportHeader)
add_library(RenderSystem SHARED)
generate_export_header(RenderSystem EXPORT_FILE_NAME export.hpp EXPORT_MACRO_NAME RENDER_SYSTEM_API)

target_compile_definitions(RenderSystem
	PRIVATE	RenderSystem_EXPORTS
	UNICODE
)

target_sources(RenderSystem
	PRIVATE ${PUBLIC_FILES}
	PRIVATE ${PRIVATE_FILES}
)

target_include_directories(RenderSystem
	PUBLIC public
	PRIVATE private
)

target_link_libraries(RenderSystem
	PUBLIC VulkanContext
	PRIVATE glfw
	PRIVATE spdlog
	PRIVATE Core
	PRIVATE imgui
	PUBLIC ozz_animation_offline
	PUBLIC ozz_base
	PUBLIC ozz_animation
)

target_precompile_headers(RenderSystem 
	PRIVATE
    <iostream>
	<cassert>
	<string>
	<memory>
	<span>
	<filesystem>
	<format>
	<fstream>
)