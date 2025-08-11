cmake_minimum_required(VERSION 3.30)
project(scanner2_mac)

set(CMAKE_CXX_STANDARD 20)

add_executable(scanner2_mac main.cpp
        Debug.h
        Scanner.cpp
        Scanner.h
        StateMachine.cpp
        StateMachine.h
        Token.cpp
        Token.h
        Symbol.h
        Symbol.cpp
        Node.h
        Node.cpp
        Parser.cpp
        Parser.h
)
