cmake_minimum_required(VERSION 3.10)
project(compilador C)

find_package(FLEX REQUIRED)
find_package(BISON REQUIRED)

BISON_TARGET(
    parser
    ${CMAKE_CURRENT_SOURCE_DIR}/src/parser.y
    ${CMAKE_CURRENT_BINARY_DIR}/parser.tab.c
    DEFINES_FILE ${CMAKE_CURRENT_BINARY_DIR}/parser.tab.h
)

FLEX_TARGET(
    scanner
    ${CMAKE_CURRENT_SOURCE_DIR}/src/lexer.l
    ${CMAKE_CURRENT_BINARY_DIR}/lex.yy.c
)

ADD_FLEX_BISON_DEPENDENCY(scanner parser)

add_executable(compilador
    ${BISON_parser_OUTPUTS}
    ${FLEX_scanner_OUTPUTS}
    src/main.c
    src/tabela.c
    src/intermediario.c
    src/semantico.c
    src/assembly.c
    src/saida.c
)

target_include_directories(compilador PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_BINARY_DIR}
)
