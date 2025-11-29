cmake_minimum_required(VERSION 3.13)
project(Learn)

# Move compiler selection BEFORE project()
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
add_library(Window STATIC src/window.cpp)
target_include_directories(Window PUBLIC include)

# Executable
add_executable(${APP_NAME} main.cpp)
target_link_libraries(${APP_NAME} PRIVATE Window)

if (BUILD_TARGET STREQUAL "web")
    set(EM_FLAGS
        -sUSE_WEBGL2=1
        -sMIN_WEBGL_VERSION=2
        -sMAX_WEBGL_VERSION=2
        -sFULL_ES3=1
    )

    set_property(TARGET ${APP_NAME} PROPERTY LINK_LANGUAGE "CXX")

    set(EM_OUTPUT_DIR "${CMAKE_SOURCE_DIR}/dist/web")
    file(MAKE_DIRECTORY ${EM_OUTPUT_DIR})
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${EM_OUTPUT_DIR})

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
    set(NATIVE_OUTPUT_DIR "${CMAKE_SOURCE_DIR}/dist/native")
    file(MAKE_DIRECTORY ${NATIVE_OUTPUT_DIR})
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${NATIVE_OUTPUT_DIR})

    target_sources(${APP_NAME} PRIVATE src/glad.c)
    target_include_directories(${APP_NAME} PRIVATE include)
    target_link_directories(${APP_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/libs)
    target_link_libraries(${APP_NAME} PRIVATE glfw3 opengl32 gdi32)
endif()