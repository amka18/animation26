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
add_library(VulkanContext SHARED)
generate_export_header(VulkanContext EXPORT_FILE_NAME export.hpp EXPORT_MACRO_NAME VULKAN_CONTEXT_API)

target_compile_definitions(VulkanContext
	PRIVATE	VulkanContext_EXPORTS
	UNICODE
)

target_sources(VulkanContext
	PRIVATE ${PUBLIC_FILES}
	PRIVATE ${PRIVATE_FILES}
)

target_include_directories(VulkanContext
	PUBLIC public
	PRIVATE private
)

target_link_libraries(VulkanContext 
	PUBLIC Vulkan::Vulkan
	PRIVATE glfw
	PRIVATE spdlog
	PRIVATE Core
	PRIVATE imgui
)

target_precompile_headers(VulkanContext 
	PRIVATE
    <iostream>
	<cassert>
	<string>
	<memory>
	<span>
	<filesystem>
	<format>
	<fstream>
	<unordered_map>
	<array>
	<functional>
)