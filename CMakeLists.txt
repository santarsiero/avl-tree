cmake_minimum_required(VERSION 3.29)
project(Pro1_Tester)

set(CMAKE_CXX_STANDARD 20)

add_executable(Pro1_Tester src/main.cpp
        src/TreeNode.cpp
        src/TreeNode.h
        src/Remove.cpp
        src/Remove.h
        src/Traversal.cpp
        src/Traversal.h)
