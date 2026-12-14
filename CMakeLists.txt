
cmake_minimum_required(VERSION 3.20)

project(c_function_parser
    VERSION 0.1.0
    LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_BUILD_TYPE Debug)

add_executable(c-function-parser
    main.c
    Lexer/lexer.c
    Parser/parser.c
    Printer/printer.c
)

target_include_directories(c-function-parser PRIVATE
    ${PROJECT_SOURCE_DIR}/Lexer
    ${PROJECT_SOURCE_DIR}/Parser
    ${PROJECT_SOURCE_DIR}/Printer
)

target_compile_options(c-function-parser PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
