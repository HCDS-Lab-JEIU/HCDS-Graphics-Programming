cmake_minimum_required(VERSION 3.20)
project(VertexCheck LANGUAGES CXX)

add_executable(VertexCheck main.cpp)
target_compile_features(VertexCheck PRIVATE cxx_std_17)
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT VertexCheck)
