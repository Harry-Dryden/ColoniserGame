cmake_minimum_required(VERSION 3.29)
project(CGame)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.2
    GIT_SHALLOW TRUE # Speeds up download by only grabbing the latest version
)
FetchContent_MakeAvailable(raylib)

FetchContent_Declare(
    fastnoiselite
    GIT_REPOSITORY https://github.com/Auburn/FastNoiseLite
    GIT_TAG master
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(fastnoiselite)

include_directories(${CMAKE_SOURCE_DIR}/include/main/cpp)

add_executable(CGame
    src/main/cpp/main.cpp
    src/main/cpp/Config.cpp
    src/main/cpp/Company.cpp
    src/main/cpp/AIController.cpp
    src/main/cpp/Game.cpp
    src/main/cpp/Good.cpp
    src/main/cpp/Goods.cpp
    src/main/cpp/Population.cpp
    src/main/cpp/Province.cpp
    src/main/cpp/ProvinceLoader.cpp
    src/main/cpp/TerrainGoods.cpp
    src/main/cpp/MapGenerator.cpp
    src/main/cpp/Agent.cpp
    src/main/cpp/Explorer.cpp
    )

target_link_libraries(CGame PRIVATE raylib)
target_include_directories(CGame PRIVATE ${fastnoiselite_SOURCE_DIR}/Cpp)