cmake_minimum_required(VERSION 3.16)
project(DungeonProject LANGUAGES CXX)

# ------------------- Стандарт языка -------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ------------------- Флаги компиляции -------------------
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic -pthread")

# ------------------- Пути -------------------
set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/include)
set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)

# ------------------- Исполняемый файл -------------------
add_executable(DungeonMain
    ${SRC_DIR}/main.cpp
    ${SRC_DIR}/npc.cpp
    ${SRC_DIR}/squirrel.cpp
    ${SRC_DIR}/orc.cpp
    ${SRC_DIR}/druid.cpp
)
target_include_directories(DungeonMain PUBLIC ${INCLUDE_DIR})

# ------------------- GoogleTest -------------------
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# ------------------- Тесты -------------------
add_executable(tests
    test/tests01.cpp
    ${SRC_DIR}/npc.cpp
    ${SRC_DIR}/squirrel.cpp
    ${SRC_DIR}/orc.cpp
    ${SRC_DIR}/druid.cpp
)
target_include_directories(tests PUBLIC ${INCLUDE_DIR})
target_link_libraries(tests PRIVATE gtest_main)
add_test(NAME DungeonTests COMMAND tests)