cmake_minimum_required(VERSION 3.20)
project(FirstOpenGL LANGUAGES C CXX)

include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

# GLFW가 창과 OpenGL 컨텍스트를 만든다.
set(GLFW_BUILD_DOCS OFF)
set(GLFW_BUILD_EXAMPLES OFF)
set(GLFW_BUILD_TESTS OFF)
set(GLFW_INSTALL OFF)
FetchContent_Declare(glfw
    URL https://codeload.github.com/glfw/glfw/zip/refs/tags/3.4
    DOWNLOAD_NAME glfw-3.4.zip
    URL_HASH SHA256=a133ddc3d3c66143eba9035621db8e0bcf34dba1ee9514a9e23e96afd39fd57a)

# GLAD 2에 들어 있는 명세로 OpenGL 3.3 Core 로더를 생성한다.
FetchContent_Declare(glad
    URL https://codeload.github.com/Dav1dde/glad/zip/refs/tags/v2.0.8
    DOWNLOAD_NAME glad-2.0.8.zip
    URL_HASH SHA256=471886d363ea2b7e2f92081266c4775de91ee971a10359bd33559f1c5a1cbb92
    SOURCE_SUBDIR cmake)
FetchContent_MakeAvailable(glfw glad)
glad_add_library(glad_gl STATIC REPRODUCIBLE API gl:core=3.3 EXTENSIONS NONE)

add_executable(Triangle main.cpp triangle.vert triangle.frag)
target_compile_features(Triangle PRIVATE cxx_std_17)
target_link_libraries(Triangle PRIVATE glfw glad_gl)
target_compile_definitions(Triangle PRIVATE SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
if(MSVC)
    target_compile_options(glfw PRIVATE /utf-8)
    target_compile_options(Triangle PRIVATE /utf-8)
    set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT Triangle)
endif()
