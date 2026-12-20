cmake_minimum_required(VERSION 3.20)

project(PotatoENC LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GDAL CONFIG REQUIRED)
find_package(PROJ CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(PotatoENC
    src/main.cpp
    src/S57Reader.cpp
)

target_include_directories(PotatoENC PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(PotatoENC PRIVATE
    GDAL::GDAL
    PROJ::proj
    glfw
    glad::glad
    OpenGL::GL
)