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
add_library(SceneManager SHARED)
generate_export_header(SceneManager EXPORT_FILE_NAME export.hpp EXPORT_MACRO_NAME SCENE_MANAGER_API)

target_compile_definitions(SceneManager
	PRIVATE	SceneManager_EXPORTS
	UNICODE
)

target_sources(SceneManager
	PRIVATE ${PUBLIC_FILES}
	PRIVATE ${PRIVATE_FILES}
)

target_include_directories(SceneManager
	PUBLIC public
	PRIVATE private
)

target_link_libraries(SceneManager
	PRIVATE spdlog
	PRIVATE Core
	PUBLIC RenderSystem
)

target_precompile_headers(SceneManager 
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