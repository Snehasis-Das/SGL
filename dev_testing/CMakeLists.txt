file(GLOB_RECURSE SOURCES "src/*.cpp")
add_executable(app ${SOURCES})
target_include_directories(app PUBLIC include)
target_link_libraries(app PRIVATE sgl)