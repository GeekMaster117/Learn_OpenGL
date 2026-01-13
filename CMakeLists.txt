cmake_minimum_required(VERSION 3.10...3.27)
project(Learn)

include(FetchContent)

set(BUILD_TARGET "native" CACHE STRING "Build target: native or web")
set_property(CACHE BUILD_TARGET PROPERTY STRINGS native web)

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(
        -g3
        -O0
        -fno-omit-frame-pointer
        -fno-inline
        -Wall
        -Wextra
    )
endif()

message(STATUS "Build target = ${BUILD_TARGET}")

if (BUILD_TARGET STREQUAL "web")
    set(APP_NAME "index")
    set(CMAKE_EXECUTABLE_SUFFIX ".js")
else()
    set(APP_NAME "app")
endif()

# Library
add_library(Window STATIC src/window/window.cpp)
target_include_directories(Window PUBLIC include)

add_library(State STATIC src/state/state.cpp)
target_include_directories(State PUBLIC include)

add_library(Datatype STATIC src/enums/datatype/datatype.cpp)
target_include_directories(Datatype PUBLIC include)

add_library(Buffer STATIC src/enums/buffer/buffer.cpp)
target_include_directories(Buffer PUBLIC include)

add_library(VertexArrayAttributeManager STATIC src/mesh/mesh_services/vertex_array_attribute_manager.cpp)
target_include_directories(VertexArrayAttributeManager PUBLIC include)
target_link_libraries(VertexArrayAttributeManager PRIVATE State Datatype)

add_library(Renderer STATIC src/renderer/renderer.cpp)
target_include_directories(Renderer PUBLIC include)
target_link_libraries(Renderer PRIVATE Datatype)

add_library(Mesh STATIC src/mesh/mesh.cpp)
target_include_directories(Mesh PUBLIC include)
target_link_libraries(Mesh PRIVATE State Buffer VertexArrayAttributeManager)

add_library(MeshRenderer STATIC src/mesh/mesh_renderer.cpp)
target_include_directories(MeshRenderer PUBLIC include)
target_link_libraries(MeshRenderer PRIVATE Renderer Mesh Shader)

add_library(Shader STATIC src/shader/shader.cpp)
target_include_directories(Shader PUBLIC include)
target_link_libraries(Shader PRIVATE State)

if (BUILD_TARGET STREQUAL "web")
    add_library(EmscriptenKey STATIC src/enums/key/backends/emscripten_key.cpp)
    target_include_directories(EmscriptenKey PUBLIC include)

    add_library(EmscriptenWindow STATIC src/window/backends/emscripten_window.cpp)
    target_include_directories(EmscriptenWindow PUBLIC include)
    target_link_libraries(EmscriptenWindow PRIVATE Window EmscriptenKey)
else()
    # GLFW
    FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG latest
    )
    FetchContent_MakeAvailable(glfw)

    add_library(OpenGLDependencies STATIC src/glad/glad.c)
    target_include_directories(OpenGLDependencies PUBLIC include)
    target_link_libraries(OpenGLDependencies PRIVATE glfw)

    add_library(GLFWKey STATIC src/enums/key/backends/glfw_key.cpp)
    target_include_directories(GLFWKey PUBLIC include)
    target_link_libraries(GLFWKey PRIVATE OpenGLDependencies)

    add_library(GLFWWindow STATIC src/window/backends/glfw_window.cpp)
    target_include_directories(GLFWWindow PUBLIC include)
    target_link_libraries(GLFWWindow PRIVATE Window GLFWKey OpenGLDependencies)

    target_link_libraries(State PRIVATE OpenGLDependencies)

    target_link_libraries(Datatype PRIVATE OpenGLDependencies)

    target_link_libraries(Buffer PRIVATE OpenGLDependencies)

    target_link_libraries(VertexArrayAttributeManager PRIVATE OpenGLDependencies)

    target_link_libraries(Shader PRIVATE OpenGLDependencies)
endif()

# Executable
if (BUILD_TARGET STREQUAL "web")
    add_executable(${APP_NAME} web_main.cpp)
else()
    add_executable(${APP_NAME} native_main.cpp)
endif()
target_include_directories(${APP_NAME} PUBLIC include)
target_link_libraries(${APP_NAME} PRIVATE Renderer MeshRenderer)

if (BUILD_TARGET STREQUAL "web")
    target_link_libraries(${APP_NAME} PRIVATE EmscriptenWindow)
else()
    target_link_libraries(${APP_NAME} PRIVATE GLFWWindow)
endif()

if (BUILD_TARGET STREQUAL "web")
    set_property(TARGET ${APP_NAME} PROPERTY LINK_LANGUAGE "CXX")

    set(EM_OUTPUT_DIR "${CMAKE_SOURCE_DIR}/dist/web")
    file(MAKE_DIRECTORY ${EM_OUTPUT_DIR})

    target_link_options(${APP_NAME} PRIVATE
        -sUSE_WEBGL2=1
        -sMIN_WEBGL_VERSION=2
        -sMAX_WEBGL_VERSION=2
        -sFULL_ES3=1
        -sALLOW_MEMORY_GROWTH=1
    )

    set_target_properties(${APP_NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${EM_OUTPUT_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${EM_OUTPUT_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${EM_OUTPUT_DIR}"
        OUTPUT_NAME "${APP_NAME}"
    )

    configure_file(
        ${CMAKE_SOURCE_DIR}/resources/index.html.in
        ${EM_OUTPUT_DIR}/index.html
        @ONLY
    )
else()
    set(NATIVE_OUTPUT_DIR "${CMAKE_SOURCE_DIR}/dist/native")
    file(MAKE_DIRECTORY ${NATIVE_OUTPUT_DIR})

    set_target_properties(${APP_NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${NATIVE_OUTPUT_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${NATIVE_OUTPUT_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${NATIVE_OUTPUT_DIR}"
        OUTPUT_NAME "${APP_NAME}"
    )
endif()