cmake_minimum_required(VERSION 3.20)
project(lb3 LANGUAGES CXX)

add_executable(lb3
        main.cpp
        status.cpp
        status.hpp
        slowing.cpp
        slowing.hpp
        overload.cpp
        overload.hpp
        burning.cpp
        burning.hpp
        shield.cpp
        shield.hpp
        ability.cpp
        ability.hpp
        healing.cpp
        healing.hpp
        area_attack.cpp
        area_attack.hpp
        ranged_attack.cpp
        ranged_attack.hpp
        teleport.cpp
        teleport.hpp
        robot.cpp
        robot.hpp
        cell.cpp
        cell.hpp
        field.cpp
        field.hpp
        battle.cpp
        levels.cpp
        input.cpp
        save.cpp
        game.hpp
        render.hpp
        factory.cpp
        factory.hpp)

set_target_properties(lb3 PROPERTIES
        CXX_STANDARD 20
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF)

