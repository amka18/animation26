cd engine/assets/shaders
@REM glslc.exe triangle.vert -o triangle.vert.spv
@REM glslc.exe triangle.frag -o triangle.frag.spv

@REM glslc.exe sprite.vert -o sprite.vert.spv
@REM glslc.exe sprite.frag -o sprite.frag.spv

@REM glslc.exe base3d.vert -o base3d.vert.spv
@REM glslc.exe base3d.frag -o base3d.frag.spv

glslc.exe main.vert -o main.vert.spv
glslc.exe main.frag -o main.frag.spv