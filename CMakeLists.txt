cmake_minimum_required(VERSION 3.13)
project(WebGLDemo)

# Use Emscripten
set(CMAKE_C_COMPILER emcc)
set(CMAKE_CXX_COMPILER em++)

# Output files as index.js / index.wasm
set(CMAKE_EXECUTABLE_SUFFIX ".js")

# Emscripten build flags
set(EM_FLAGS
    "-sUSE_WEBGL2=1"
    "-sMIN_WEBGL_VERSION=2"
    "-sMAX_WEBGL_VERSION=2"
    "-sFULL_ES3=1"
)

# Library
add_library(Window STATIC
    src/window.cpp
)
target_include_directories(Window PUBLIC include)

# Executable
add_executable(index main.cpp)

target_link_libraries(index PRIVATE Window)
target_link_options(index PRIVATE ${EM_FLAGS})

# HTML generation
configure_file(
    ${CMAKE_SOURCE_DIR}/resources/index.html.in
    ${CMAKE_BINARY_DIR}/index.html
    @ONLY
)