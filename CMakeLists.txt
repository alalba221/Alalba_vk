cmake_minimum_required(VERSION 3.24)
project(Alalba_VK LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

find_package(Vulkan 1.3 REQUIRED)

set(VENDOR ${CMAKE_SOURCE_DIR}/Alalba_VK/vendor)

# GLFW: the vendored copy ships without its own CMakeLists.txt
set(GLFW_SRC ${VENDOR}/GLFW/src)
add_library(GLFW STATIC
  ${GLFW_SRC}/context.c ${GLFW_SRC}/init.c ${GLFW_SRC}/input.c ${GLFW_SRC}/monitor.c
  ${GLFW_SRC}/vulkan.c ${GLFW_SRC}/window.c ${GLFW_SRC}/egl_context.c ${GLFW_SRC}/osmesa_context.c)
target_include_directories(GLFW SYSTEM PUBLIC ${VENDOR}/GLFW/include)
if(WIN32)
  target_sources(GLFW PRIVATE
    ${GLFW_SRC}/win32_init.c ${GLFW_SRC}/win32_joystick.c ${GLFW_SRC}/win32_monitor.c
    ${GLFW_SRC}/win32_time.c ${GLFW_SRC}/win32_thread.c ${GLFW_SRC}/win32_window.c ${GLFW_SRC}/wgl_context.c)
  target_compile_definitions(GLFW PRIVATE _GLFW_WIN32 _CRT_SECURE_NO_WARNINGS)
else()
  find_package(X11 REQUIRED COMPONENTS Xrandr Xinerama Xcursor Xi Xkb)
  find_package(Threads REQUIRED)
  target_sources(GLFW PRIVATE
    ${GLFW_SRC}/x11_init.c ${GLFW_SRC}/x11_monitor.c ${GLFW_SRC}/x11_window.c ${GLFW_SRC}/xkb_unicode.c
    ${GLFW_SRC}/posix_time.c ${GLFW_SRC}/posix_thread.c ${GLFW_SRC}/glx_context.c ${GLFW_SRC}/linux_joystick.c)
  target_compile_definitions(GLFW PRIVATE _GLFW_X11 _DEFAULT_SOURCE)
  target_link_libraries(GLFW PUBLIC X11::X11 Threads::Threads ${CMAKE_DL_LIBS} m)
endif()

set(IMGUI ${VENDOR}/imgui-docking)
add_library(ImGui STATIC
  ${IMGUI}/imgui.cpp ${IMGUI}/imgui_draw.cpp ${IMGUI}/imgui_tables.cpp ${IMGUI}/imgui_widgets.cpp ${IMGUI}/imgui_demo.cpp)
target_include_directories(ImGui SYSTEM PUBLIC ${IMGUI})

file(GLOB_RECURSE ALALBA_SOURCES CONFIGURE_DEPENDS Alalba_VK/src/*.cpp Alalba_VK/src/*.h)
add_library(Alalba_VK STATIC ${ALALBA_SOURCES} ${VENDOR}/VMA/include/vk_mem_alloc.cpp)
target_precompile_headers(Alalba_VK PRIVATE Alalba_VK/src/pch.h)
target_include_directories(Alalba_VK PUBLIC Alalba_VK/src)
target_include_directories(Alalba_VK SYSTEM PUBLIC
  ${VENDOR} ${VENDOR}/spdlog/include ${VENDOR}/glm ${VENDOR}/tiny_obj_loader
  ${VENDOR}/tinygltf ${VENDOR}/VMA/include ${VENDOR}/entt/include)
target_compile_definitions(Alalba_VK PUBLIC
  GLFW_INCLUDE_VULKAN GLFW_INCLUDE_NONE GLM_FORCE_DEPTH_ZERO_TO_ONE GLM_FORCE_RADIANS
  $<IF:$<CONFIG:Debug>,ALALBA_DEBUG,ALALBA_RELEASE>
  $<$<BOOL:${WIN32}>:ALALBA_PLATFORM_WINDOWS>
  $<$<BOOL:${WIN32}>:_CRT_SECURE_NO_WARNINGS>)
target_link_libraries(Alalba_VK PUBLIC GLFW ImGui Vulkan::Vulkan)

# Third-party code: silence warnings so ours stay visible
target_compile_options(GLFW PRIVATE -w)
target_compile_options(ImGui PRIVATE -w)
set_source_files_properties(${VENDOR}/VMA/include/vk_mem_alloc.cpp PROPERTIES COMPILE_OPTIONS -w)

# Run each app from its own folder: models and shaders are loaded relative to the working directory
foreach(APP Sandbox RayTracer Particle)
  add_executable(${APP} ${APP}/src/App.cpp)
  target_link_libraries(${APP} PRIVATE Alalba_VK)
endforeach()

# "shaders" is built on request only, it overwrites the .spv files kept in the repository
if(TARGET Vulkan::glslc)
  file(GLOB SHADERS CONFIGURE_DEPENDS */shaders/*.vert */shaders/*.frag */shaders/*.comp)
  add_custom_target(shaders)
  foreach(SHADER ${SHADERS})
    add_custom_command(TARGET shaders POST_BUILD COMMAND Vulkan::glslc ${SHADER} -o ${SHADER}.spv)
  endforeach()
endif()
