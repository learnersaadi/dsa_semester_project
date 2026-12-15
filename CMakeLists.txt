cmake_minimum_required(VERSION 3.21)

project(PakistanArmyRankSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_PREFIX_PATH "G:/Qt/6.12.1/mingw_64")

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(PakistanArmyRankSystem
    main.cpp
)

target_link_libraries(PakistanArmyRankSystem
    PRIVATE Qt6::Widgets
)