cmake_minimum_required(VERSION 3.20)
project(FirstD3D11 LANGUAGES CXX)

if(NOT WIN32)
    message(FATAL_ERROR "This project needs Windows and the Windows SDK.")
endif()

# Visual Studio에서는 HLSL 파일을 편집만 한다. 컴파일은 프로그램 시작 시 수행한다.
set_source_files_properties(triangle.hlsl PROPERTIES HEADER_FILE_ONLY TRUE)
add_executable(Triangle main.cpp triangle.hlsl)
target_compile_features(Triangle PRIVATE cxx_std_17)
target_compile_definitions(Triangle PRIVATE
    UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX
    SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(Triangle PRIVATE d3d11 dxgi d3dcompiler user32)
if(MSVC)
    target_compile_options(Triangle PRIVATE /utf-8 /W4)
endif()
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT Triangle)
