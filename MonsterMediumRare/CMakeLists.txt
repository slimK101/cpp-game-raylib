cmake_minimum_required(VERSION 4.0.2)

project(MonsterMediumRare)


set(RAYLIB_DIR "${CMAKE_SOURCE_DIR}/external/raylib")

include_directories(${RAYLIB_DIR}/include)

file(GLOB_RECURSE SOURCES "src/*.cpp" "src/*.h")

add_executable(${PROJECT_NAME} 
    ${SOURCES}
)

if (WIN32)
    # Windows setup
    target_link_libraries(${PROJECT_NAME}
        ${RAYLIB_DIR}/lib/raylib.lib
        winmm
        gdi32
        opengl32
    )
endif()

