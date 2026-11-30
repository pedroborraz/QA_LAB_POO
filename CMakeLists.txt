cmake_minimum_required(VERSION 3.16)
project(LAB_QA_U2 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# o portao de avisos rigoroso
set(PORTAO_AVISOS
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wold-style-cast
    -Wcast-align
    -Wconversion
    -Wsign-conversion
    -Wnon-virtual-dtor
    -Wdouble-promotion
    -Wformat=2
    -Werror
)

# biblioteca de classes do dominio
add_library(LAB_QA_U2
    src/ensaio_laboratorial.cpp
    src/ensaio_umidade.cpp
    src/ensaio_microbiologico.cpp
    src/ensaio_cozimento.cpp
    src/historico_lote.cpp
)

target_include_directories(LAB_QA_U2 PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(LAB_QA_U2 PRIVATE
    ${PORTAO_AVISOS}
)

# executavel de demonstracao
add_executable(programa_demonstracao
    src/main.cpp
)

target_link_libraries(programa_demonstracao PRIVATE
    LAB_QA_U2
)

target_compile_options(programa_demonstracao PRIVATE
    ${PORTAO_AVISOS}
)
