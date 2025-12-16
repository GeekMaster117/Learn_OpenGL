cmake_minimum_required(VERSION 3.13)
project(Learn)

include(FetchContent)

set(BUILD_TARGET "native" CACHE STRING "Build target: native or web")
set_property(CACHE BUILD_TARGET PROPERTY STRINGS native web)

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

if (BUILD_TARGET STREQUAL "web")
    add_library(EmscriptenWindow STATIC src/window/backends/emscripten_window.cpp)
    target_include_directories(EmscriptenWindow PUBLIC include)

    target_link_libraries(EmscriptenWindow PRIVATE Window)
else()
    add_library(GLFWWindow STATIC src/window/backends/glfw_window.cpp)
    target_include_directories(GLFWWindow PUBLIC include)
    target_link_libraries(GLFWWindow PRIVATE Window)

    add_library(VertexArrayAttributeManager STATIC src/renderer/backend_services/vertex_array_attribute_manager.cpp)
    target_include_directories(VertexArrayAttributeManager PUBLIC include)

    add_library(OpenGLRenderer STATIC src/renderer/backends/opengl_renderer.cpp)
    target_include_directories(OpenGLRenderer PUBLIC include)
    target_link_libraries(OpenGLRenderer PRIVATE VertexArrayAttributeManager)
endif()

# Executable
add_executable(${APP_NAME} main.cpp)
target_link_libraries(${APP_NAME} PRIVATE Window)

if (BUILD_TARGET STREQUAL "web")
    target_link_libraries(${APP_NAME} PRIVATE EmscriptenWindow)
else()
    target_link_libraries(${APP_NAME} PRIVATE GLFWWindow OpenGLRenderer)
endif()

if (BUILD_TARGET STREQUAL "web")
    set(EM_FLAGS
        -o3
        -sUSE_WEBGL2=1
        -sMIN_WEBGL_VERSION=2
        -sMAX_WEBGL_VERSION=2
        -sFULL_ES3=1
    )

    set_property(TARGET ${APP_NAME} PROPERTY LINK_LANGUAGE "CXX")

    set(EM_OUTPUT_DIR "${CMAKE_SOURCE_DIR}/dist/web")
    file(MAKE_DIRECTORY ${EM_OUTPUT_DIR})

    target_link_options(${APP_NAME} PRIVATE ${EM_FLAGS})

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
    set(NATIVE_FLAGS
        -o3
    )

    set(NATIVE_OUTPUT_DIR "${CMAKE_SOURCE_DIR}/dist/native")
    file(MAKE_DIRECTORY ${NATIVE_OUTPUT_DIR})

    # GLAD
    set(GLAD_PROFILE "core")
    set(GLAD_API "gl=3.3")
    set(GLAD_GENERATOR "c")

    FetchContent_Declare(
        glad
        GIT_REPOSITORY https://github.com/Dav1dde/glad.git
        GIT_TAG master
    )
    FetchContent_MakeAvailable(glad)

    # GLFW
    FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG latest
    )
    FetchContent_MakeAvailable(glfw)

    target_link_options(${APP_NAME} PRIVATE ${NATIVE_FLAGS})

    target_link_libraries(${APP_NAME} PRIVATE glad glfw)
    target_include_directories(${APP_NAME} PRIVATE ${glad_SOURCE_DIR}/include)

    set_target_properties(${APP_NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${NATIVE_OUTPUT_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${NATIVE_OUTPUT_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${NATIVE_OUTPUT_DIR}"
        OUTPUT_NAME "${APP_NAME}"
    )
endif()