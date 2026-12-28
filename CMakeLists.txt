cmake_minimum_required(VERSION 3.16)
project(SpongeBobWorld C CXX)
set(CMAKE_CXX_STANDARD 17)

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(glm CONFIG REQUIRED)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_executable(app ${SOURCES} src/glad.c)
target_include_directories(app PRIVATE include src)
target_compile_definitions(app PRIVATE ROOT="${CMAKE_SOURCE_DIR}/")
target_link_libraries(app PRIVATE glfw OpenGL::GL glm::glm ${CMAKE_DL_LIBS})
