cmake_minimum_required(VERSION 3.18)
project(deltaMenu CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC -O2 -s -fvisibility=hidden")

add_library(deltaMenu SHARED src/main.cpp)
target_link_libraries(deltaMenu log android)
