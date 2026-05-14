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
add_library(ImGuiModule SHARED)
generate_export_header(ImGuiModule EXPORT_FILE_NAME export.hpp EXPORT_MACRO_NAME IMGUI_MODULE_API)

target_compile_definitions(ImGuiModule
	PRIVATE	ImGuiModule_EXPORTS
	UNICODE
)

target_sources(ImGuiModule
	PRIVATE ${PUBLIC_FILES}
	PRIVATE ${PRIVATE_FILES}
)

target_include_directories(ImGuiModule
	PUBLIC public
	PRIVATE private
	PUBLIC ${std_image_SOURCE_DIR}
)

target_link_libraries(ImGuiModule
	PUBLIC VulkanContext
	PRIVATE glfw
	PRIVATE spdlog
	PRIVATE Core
	PUBLIC imgui
	PRIVATE RenderSystem
)

target_precompile_headers(ImGuiModule 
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