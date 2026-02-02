cmake_minimum_required(VERSION 3.10)
project(SimpleCompiler)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${PROJECT_SOURCE_DIR}/include)

# Main compiler executable
add_executable(compiler 
    src/main.cpp
    src/lexer.cpp
    src/ast.cpp
    src/parser.cpp
)

# Optional: Add compiler flags for better warnings
if(MSVC)
    target_compile_options(compiler PRIVATE /W4)
else()
    target_compile_options(compiler PRIVATE -Wall -Wextra -Wpedantic)
endif()
