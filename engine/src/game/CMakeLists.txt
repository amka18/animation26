file(GLOB 
	PRIVATE_FILES 
	private/*.hpp
	private/*.cpp
)

add_executable(Game)

target_sources(Game
	PRIVATE ${PRIVATE_FILES}
)

target_link_libraries(Game 
	PRIVATE glfw
	PRIVATE RenderSystem
	PRIVATE Core
	PRIVATE spdlog
)

target_include_directories(Game
	PRIVATE private
	PUBLIC public
	PUBLIC ${glfw_SOURCE_DIR}
	PUBLIC ${spdlog_SOURCE_DIR}
)

target_compile_definitions(Game
	PRIVATE UNICODE
)

target_precompile_headers(Game PRIVATE
    <iostream>
	<format>
	<cassert>
	<filesystem>
	<memory>
)

