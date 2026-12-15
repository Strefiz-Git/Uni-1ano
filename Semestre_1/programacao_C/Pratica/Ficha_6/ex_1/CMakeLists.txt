cmake_minimum_required(VERSION 4.3)
project(ex_1 C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 20)

add_executable(ex_1 main.cpp
        funcoesgenericas.c
        funcoesalunos.c
        funcoesreservas.c)
