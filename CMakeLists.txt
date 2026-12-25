cmake_minimum_required(VERSION 3.16)

project(Bookstore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(code
    src/main.cpp
    src/Bookstore.cpp
    src/Command.cpp
    src/User.cpp
    src/Utility.cpp
    src/MemoryRiver.cpp
    src/Multimap.cpp
    src/Book.cpp
)

target_include_directories(code PRIVATE include)

target_compile_options(code PRIVATE -Wall -Wextra)