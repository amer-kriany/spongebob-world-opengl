cmake_minimum_required(VERSION 3.16)
project(SpongeBobWorld C CXX)
set(CMAKE_CXX_STANDARD 17)

find_package(OpenGL REQUIRED)

# libraries are downloaded automatically, nobody has to install them
include(FetchContent)

# GLM (math)
FetchContent_Declare(glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1)
FetchContent_MakeAvailable(glm)

# GLFW (window and input): use the installed one, otherwise download it
find_package(glfw3 QUIET)
if(NOT glfw3_FOUND)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "")
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "")
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "")
    FetchContent_Declare(glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4)
    FetchContent_MakeAvailable(glfw)
endif()

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_executable(app ${SOURCES} src/glad.c)
target_include_directories(app PRIVATE include src)
target_compile_definitions(app PRIVATE ROOT=\"${CMAKE_SOURCE_DIR}/\")
target_link_libraries(app glfw glm::glm OpenGL::GL ${CMAKE_DL_LIBS})
