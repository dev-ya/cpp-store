
cmake_minimum_required(VERSION 3.20)

project(CPPStore
    VERSION 0.0.1
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(cppstore
    src/cpp-store.cpp
    src/front-end/token.cpp
    src/front-end/lexer.cpp
)

target_include_directories(cppstore PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)
