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
add_library(Core SHARED)
generate_export_header(Core EXPORT_FILE_NAME export.hpp EXPORT_MACRO_NAME CORE_API)

target_compile_definitions(Core
	PRIVATE	Core_EXPORTS
	UNICODE
)

target_sources(Core
	PRIVATE ${PUBLIC_FILES}
	PRIVATE ${PRIVATE_FILES}
)

target_include_directories(Core 
	PUBLIC public
	PRIVATE private
	PUBLIC ${glfw_SOURCE_DIR}/include
)

target_link_libraries(Core 
	PRIVATE spdlog
	PRIVATE glfw
	PRIVATE Vulkan::Vulkan
	PUBLIC imgui
)

target_precompile_headers(Core 
	PRIVATE
	<cassert>
	<string>
	<filesystem>
	<format>
	<chrono>
)