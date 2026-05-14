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
add_library(AnimationSystem SHARED)
generate_export_header(AnimationSystem EXPORT_FILE_NAME export.hpp EXPORT_MACRO_NAME ANIMATION_SYSTEM_API)

target_compile_definitions(AnimationSystem
	PRIVATE	AnimationSystem_EXPORTS
	UNICODE
)

target_sources(AnimationSystem
	PRIVATE ${PUBLIC_FILES}
	PRIVATE ${PRIVATE_FILES}
)

target_include_directories(AnimationSystem
	PUBLIC public
	PRIVATE private
)

target_link_libraries(AnimationSystem
	PRIVATE spdlog
	PRIVATE Core
	PRIVATE SceneManager
	PRIVATE RenderSystem
	PUBLIC ozz_base
	PUBLIC ozz_animation
	PUBLIC ozz_animation_offline
)

target_precompile_headers(AnimationSystem 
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