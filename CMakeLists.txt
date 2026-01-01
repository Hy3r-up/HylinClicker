cmake_minimum_required(VERSION 3.20)

project(HylinClicker)

find_package(wxWidgets CONFIG REQUIRED COMPONENTS core base)

add_executable(HylinClicker main.cpp)

target_link_libraries(HylinClicker wx::core)
