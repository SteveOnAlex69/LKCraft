cmake_minimum_required(VERSION 3.25)

project(LKCraft VERSION 0.1.0 LANGUAGES C CXX)

if(NOT WIN32 OR NOT MSVC)
    message(FATAL_ERROR "LKCraft requires native Windows and the MSVC toolchain.")
endif()
if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8 OR NOT CMAKE_SYSTEM_PROCESSOR MATCHES "^(AMD64|amd64|x86_64|X86_64)$")
    message(FATAL_ERROR "LKCraft requires an x64 build. Use an x64 preset and developer shell.")
endif()

# Use the static MSVC runtime consistently for the application and dependencies.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

include(FetchContent)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build dependencies statically" FORCE)
set(GLFW_LIBRARY_TYPE STATIC CACHE STRING "Build GLFW statically" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "Disable GLFW examples" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "Disable GLFW tests" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "Disable GLFW documentation" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "Disable GLFW install rules" FORCE)
set(USE_MSVC_RUNTIME_LIBRARY_DLL OFF CACHE BOOL "Use GLFW's static MSVC runtime" FORCE)

# GLFW 3.5.1: pin the release commit instead of a moving branch or tag.
FetchContent_Declare(glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG d9d6f0f1f967807ffade6598ea9a631ebaf37a56
    GIT_PROGRESS TRUE
    UPDATE_DISCONNECTED TRUE
)
FetchContent_MakeAvailable(glfw)

add_library(glad STATIC third_party/glad/src/gl.c)
add_library(glad::glad ALIAS glad)
target_include_directories(glad SYSTEM PUBLIC 
	"${CMAKE_CURRENT_SOURCE_DIR}/third_party/glad/include"
	"${CMAKE_CURRENT_SOURCE_DIR}/third_party/")
set_target_properties(glad PROPERTIES
    C_STANDARD 99
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS NO
)

# Discover application files recursively and reconfigure when files are added or removed.
file(GLOB_RECURSE VOXEL_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
)
add_executable(voxel ${VOXEL_SOURCES})
target_include_directories(voxel PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_compile_features(voxel PRIVATE cxx_std_20)
set_target_properties(voxel PROPERTIES CXX_EXTENSIONS NO)
target_compile_options(voxel PRIVATE /W4 /permissive- /Zc:__cplusplus /utf-8)
target_compile_definitions(voxel PRIVATE 
    GLFW_INCLUDE_NONE 
    WIN32_LEAN_AND_MEAN 
    NOMINMAX
    PROJECT_DIR="${CMAKE_SOURCE_DIR}")
target_link_libraries(voxel PRIVATE glfw glad::glad)

set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT voxel)
