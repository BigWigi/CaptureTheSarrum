cmake_minimum_required(VERSION 4.3)
project(CaptureTheSarrum)

set(CMAKE_CXX_STANDARD 20)

add_executable(CaptureTheSarrum main.cpp
        cmdCursorTest.cpp
        myChess.cpp
        WordSearch.cpp
        chessV0.cpp)
