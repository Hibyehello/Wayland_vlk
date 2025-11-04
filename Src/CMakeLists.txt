add_executable(vulkan_test
  Application.cpp
  Application.h
  EventHandler.h
  EventHandler.cpp
  Main.cpp
  SharedMemory.h
  Window.cpp
  Window.h
  Renderer/Renderer.cpp
  Renderer/Renderer.h
  wayland/wayland.cpp
  wayland/wayland.h
  xdg/xdg-shell-client-protocol.h
  xdg/xdg-shell-protocol.c
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(vulkan_test PUBLIC Debug)
endif()

pkg_check_modules(WAYLAND REQUIRED wayland-client IMPORTED_TARGET)
pkg_check_modules(XKBCOMMON REQUIRED xkbcommon IMPORTED_TARGET)
pkg_check_modules(VULKAN REQUIRED vulkan IMPORTED_TARGET)
target_link_libraries(vulkan_test
    PRIVATE
        wayland-client
        xkbcommon
        vulkan
)

set_target_properties(vulkan_test PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")