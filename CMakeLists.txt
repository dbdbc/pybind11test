cmake_minimum_required(VERSION 3.24 FATAL_ERROR)

project(pybind11test
        VERSION 0.1.0
        LANGUAGES C CXX)
        
add_subdirectory(extern/pybind11)
pybind11_add_module(${PROJECT_NAME} pybindings.cpp)

set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD 14)
set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD_REQUIRED ON)
set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_EXTENSIONS OFF)

target_include_directories(${PROJECT_NAME} PUBLIC include extern/pybind11/include)
