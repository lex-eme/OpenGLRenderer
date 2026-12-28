cmake_minimum_required(VERSION 3.31.6)
project(OpenGLRenderer)

set(CMAKE_CXX_STANDARD 20)

add_subdirectory(dependencies)
add_subdirectory(Bottleneck)
add_subdirectory(BottleEditor)
add_subdirectory(Viewer)