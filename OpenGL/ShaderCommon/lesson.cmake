if(NOT WIN32)
  message(FATAL_ERROR "These lessons use the Windows SDK and WGL.")
endif()

set(common "${CMAKE_CURRENT_LIST_DIR}/../Common")
add_library(Lab STATIC "${common}/lab.cpp" "${common}/shaders.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/room.cpp")
target_compile_features(Lab PUBLIC cxx_std_17)
target_compile_definitions(Lab PUBLIC WIN32_LEAN_AND_MEAN NOMINMAX)
target_include_directories(Lab PUBLIC "${common}" "${CMAKE_CURRENT_LIST_DIR}"
    "${CMAKE_CURRENT_LIST_DIR}/../../Shared")
target_link_libraries(Lab PUBLIC opengl32 gdi32 user32)

foreach(target IN ITEMS Start Solution Bug Challenge)
  add_executable(${target} ${target}/main.cpp)
  target_link_libraries(${target} PRIVATE Lab)
endforeach()
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT Start)

# The intentionally incorrect rendering should reproduce its known symptom.
# Start is left out because students edit it.
enable_testing()
foreach(target IN ITEMS Solution Bug Challenge)
  add_test(NAME Pixels.${target} COMMAND "${CMAKE_COMMAND}"
    "-DPROGRAM=$<TARGET_FILE:${target}>" "-DCASE=${target}"
    "-DTEST=${CMAKE_CURRENT_SOURCE_DIR}/CheckFrame.cmake"
    -P "${common}/check.cmake")
endforeach()
