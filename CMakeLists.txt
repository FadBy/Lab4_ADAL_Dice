cmake_minimum_required(VERSION 3.10)
project(DiceSimulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(dice_simulator main.cpp Dice.cpp)