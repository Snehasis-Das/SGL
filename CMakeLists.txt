cmake_minimum_required(VERSION 3.16)

project(SGL)

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_library(sgl
    ${SOURCES}
)

target_include_directories(sgl PUBLIC include)

target_link_libraries(sgl PRIVATE
    user32
    gdi32
    xaudio2
)

add_subdirectory(dev_testing)