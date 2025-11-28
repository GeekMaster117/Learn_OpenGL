cmake_minimum_required(VERSION 3.13)
project(WebGLDemo)

# Use Emscripten
set(CMAKE_C_COMPILER emcc)
set(CMAKE_CXX_COMPILER em++)

# Output files as index.js / index.wasm (HTML generated separately)
set(CMAKE_EXECUTABLE_SUFFIX ".js")

# Build flags
set(EM_FLAGS
    "-sUSE_WEBGL2=1"
    "-sMIN_WEBGL_VERSION=2"
    "-sMAX_WEBGL_VERSION=2"
    "-sFULL_ES3=1"
)

# C++ source → index.js + index.wasm
add_executable(index main.cpp)
target_link_options(index PRIVATE ${EM_FLAGS})

# ---- HTML generation step ----

# Copy index.html.in → build/index.html
configure_file(
    ${CMAKE_SOURCE_DIR}/resources/index.html.in
    ${CMAKE_BINARY_DIR}/index.html
    @ONLY
)