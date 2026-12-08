cmake_minimum_required(VERSION 4.0)
project(galigo)

set(CMAKE_CXX_STANDARD 20)

# Ensure the policy is set to NEW to honor the empty submodule list
cmake_policy(SET CMP0096 NEW)
set(FETCHCONTENT_QUIET FALSE)

set(DIABLE_SDL OFF CACHE BOOL "Don' look for or attempt to use SDL in the code base. This will prevent the controller on the cabinet frm working.")

#if linux
if(UNIX AND NOT APPLE AND NOT DIABLE_SDL)
#-DSDL_X11_XSCRNSAVER=OFF -DSDL_X11_XTEST=OFF
    set(SDL_X11_XSCRNSAVER OFF CACHE BOOL "Disable X11 XScreenSaver support" FORCE)
    set(SDL_X11_XTEST OFF CACHE BOOL "Disable X11 tests" FORCE)
endif ()

# raylib
find_package(raylib QUIET)
include(FetchContent)
if (NOT raylib_FOUND)
    FetchContent_Declare(
            raylib
            GIT_REPOSITORY https://github.com/raysan5/raylib.git
            GIT_TAG 6.2
            GIT_SUBMODULES ""
            GIT_PROGRESS   TRUE
    )

    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(raylib)
endif()

if(NOT DIABLE_SDL)
    find_package(SDL3 CONFIG QUIET)
    if(NOT SDL3_FOUND)
        message("SDL3 not found installed on the system, downloading...")
        set(SDL_TESTS OFF CACHE BOOL "Disable SDL test suite" FORCE)
        # screw all that complicated install and command line args stuf, this is way easier
        FetchContent_Declare(
                SDL3
                GIT_REPOSITORY https://github.com/libsdl-org/SDL
                GIT_TAG release-3.4.14
                GIT_PROGRESS   TRUE
        )

        FetchContent_MakeAvailable(SDL3)
    endif()
endif ()

# asset compiler
add_executable(compile_resource compile_resource.cpp)
set_property(TARGET compile_resource PROPERTY RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/temp")
set(ASSET_OUTPUT_HEADER "${CMAKE_CURRENT_BINARY_DIR}/assets.h")
set(ASSET_OUTPUT_SOURCE "${CMAKE_CURRENT_BINARY_DIR}/assets.c")
file(GLOB ASSET_STUFF "${CMAKE_CURRENT_SOURCE_DIR}/assets/*")

add_custom_command(
        OUTPUT ${ASSET_OUTPUT_HEADER} ${ASSET_OUTPUT_SOURCE}
        COMMAND $<TARGET_FILE:compile_resource> ${ASSET_STUFF}
        DEPENDS compile_resource ${ASSET_STUFF}
        WORKING_DIRECTORY ${CMAKE_CURRENT_BIN_DIR}
)


add_executable(galigo main.cpp inputManager.cpp ${ASSET_OUTPUT_SOURCE}
        gameLogic.cpp
        gameLogic.hpp
        assetLoader.cpp
        assetLoader.hpp
        gameLogic.hpp
        enemy.cpp
        snake.cpp
        player.cpp
        player.h
        util.cpp
        util.hpp
        projectile.cpp
        projectile.h)

if(DIABLE_SDL)
    target_compile_definitions(galigo PRIVATE DONT_USE_SDL)
endif ()
target_include_directories(galigo PRIVATE ${CMAKE_CURRENT_BINARY_DIR})
target_link_libraries(galigo PRIVATE raylib SDL3::SDL3)
