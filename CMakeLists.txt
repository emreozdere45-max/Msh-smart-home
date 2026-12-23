cmake_minimum_required(VERSION 3.10)
project(MSH_Smart_Home CXX)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Tum proje
add_executable(msh main.cpp)

# Her gelistiricinin kendi modulu ve testi
add_subdirectory(devices)
add_subdirectory(mode_state)
add_subdirectory(observer_detection)
add_subdirectory(security_system)
add_subdirectory(menu_pages)
