cmake_minimum_required(VERSION 3.16)
project(solar_mppt_controller CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra)

add_executable(test_mppt
    src/main.cpp
    src/MPPTController.cpp
)

target_include_directories(test_mppt PRIVATE include)
