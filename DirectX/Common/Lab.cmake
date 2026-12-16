if(NOT WIN32)
  message(FATAL_ERROR "The Direct3D 11 labs require Windows and the Windows SDK.")
endif()

set(LAB_DIR "${CMAKE_CURRENT_LIST_DIR}")
add_library(Lab STATIC "${LAB_DIR}/lab.cpp" "${LAB_DIR}/lab.h")
target_include_directories(Lab PUBLIC "${LAB_DIR}" "${LAB_DIR}/../../Shared")
target_compile_features(Lab PUBLIC cxx_std_17)
target_compile_definitions(Lab PUBLIC WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
target_link_libraries(Lab PUBLIC d3d11 dxgi d3dcompiler user32)

foreach(case IN ITEMS Start Solution Challenge)
  add_executable(${case} ${case}/main.cpp)
  target_link_libraries(${case} PRIVATE Lab)
endforeach()
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT Start)

enable_testing()
foreach(case IN ITEMS Solution Challenge)
  add_test(NAME DX${LESSON}.${case} COMMAND "${CMAKE_COMMAND}"
    -DPROGRAM=$<TARGET_FILE:${case}> -DCASE=${case} -DLESSON=${LESSON}
    -P "${LAB_DIR}/CheckFrame.cmake")
endforeach()
