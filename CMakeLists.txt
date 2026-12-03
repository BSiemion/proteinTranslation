cmake_minimum_required(VERSION 4.3)
project(proteinTranslation C)

set(CMAKE_C_STANDARD 11)

add_executable(proteinTranslation main.c
        protein_translation.c
        protein_translation.h)
