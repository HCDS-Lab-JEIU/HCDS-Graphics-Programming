if(NOT WIN32)
  message(FATAL_ERROR "These lessons use the Windows SDK and WGL.")
endif()

add_library(Lab STATIC "${CMAKE_CURRENT_LIST_DIR}/lab.cpp" "${CMAKE_CURRENT_LIST_DIR}/shaders.cpp")
target_compile_features(Lab PUBLIC cxx_std_17)
target_compile_definitions(Lab PUBLIC WIN32_LEAN_AND_MEAN NOMINMAX)
target_include_directories(Lab PUBLIC "${CMAKE_CURRENT_LIST_DIR}" "${CMAKE_CURRENT_LIST_DIR}/../../Shared")
target_link_libraries(Lab PUBLIC opengl32 gdi32 user32)

foreach(target IN ITEMS Start Solution Challenge)
  add_executable(${target} ${target}/main.cpp)
  target_link_libraries(${target} PRIVATE Lab)
endforeach()

set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT Start)

# Student edits to Start are intentionally excluded from the reference tests.
enable_testing()
foreach(target IN ITEMS Solution Challenge)
  add_test(NAME Pixels.${target} COMMAND "${CMAKE_COMMAND}"
    "-DPROGRAM=$<TARGET_FILE:${target}>" "-DCASE=${target}"
    "-DTEST=${CMAKE_CURRENT_SOURCE_DIR}/CheckFrame.cmake"
    -P "${CMAKE_CURRENT_LIST_DIR}/check.cmake")
endforeach()
