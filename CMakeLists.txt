cmake_minimum_required(VERSION 3.16)
project(SpongeBobWorld C CXX)
set(CMAKE_CXX_STANDARD 17)
if(MSVC)
    add_compile_options(/utf-8)   # Arabic comments, needed on Windows
endif()

find_package(OpenGL REQUIRED)
find_package(Threads REQUIRED)

# libraries are downloaded automatically, nobody has to install them
include(FetchContent)

# show download progress, so it never looks frozen
set(FETCHCONTENT_QUIET OFF)

# GLM (math): use the installed one, otherwise download it
find_package(glm QUIET)
if(NOT TARGET glm::glm)
    message(STATUS "Downloading GLM, please wait...")
    FetchContent_Declare(glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG 1.0.1
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE)
    FetchContent_MakeAvailable(glm)
endif()

# GLFW (window and input): use the installed one, otherwise download it
find_package(glfw3 QUIET)
if(NOT glfw3_FOUND)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "")
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "")
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "")
    FetchContent_Declare(glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE)
    FetchContent_MakeAvailable(glfw)
endif()

# miniaudio (sound): one header file
FetchContent_Declare(miniaudio
    GIT_REPOSITORY https://github.com/mackron/miniaudio.git
    GIT_TAG 0.11.21
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE)
FetchContent_MakeAvailable(miniaudio)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_executable(app ${SOURCES} src/glad.c)
target_include_directories(app PRIVATE include src ${miniaudio_SOURCE_DIR})
target_compile_definitions(app PRIVATE ROOT=\"${CMAKE_SOURCE_DIR}/\" NOMINMAX)
target_link_libraries(app glfw glm::glm OpenGL::GL Threads::Threads ${CMAKE_DL_LIBS})
if(UNIX)
    target_link_libraries(app m)
endif()