cmake_minimum_required(VERSION 3.20)
project(HCDSTriangle LANGUAGES CXX)

if(NOT WIN32)
  message(FATAL_ERROR "This exercise uses Windows/WGL. Build on Windows with OpenGL 3.3+.")
endif()

add_library(Lab STATIC Common/lab.cpp Common/lab.h)
target_compile_features(Lab PUBLIC cxx_std_17)
target_compile_definitions(Lab PUBLIC WIN32_LEAN_AND_MEAN NOMINMAX)
target_include_directories(Lab PUBLIC Common)
target_link_libraries(Lab PUBLIC opengl32 gdi32 user32)

foreach(target IN ITEMS Start Solution Challenge)
  add_executable(${target} ${target}/main.cpp)
  target_link_libraries(${target} PRIVATE Lab)
endforeach()

set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT Start)

# Start is the learner's workspace. Only compare the two supplied references.
enable_testing()
foreach(target IN ITEMS Solution Challenge)
  add_test(NAME Pixels.${target} COMMAND "${CMAKE_COMMAND}"
    "-DPROGRAM=$<TARGET_FILE:${target}>" "-DCASE=${target}"
    -P "${CMAKE_CURRENT_SOURCE_DIR}/CheckFrame.cmake")
endforeach()
