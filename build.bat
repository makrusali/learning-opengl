@echo off

clang shader_interpolation.cpp glad.c -o ./build/main.exe -I./libraries/includes -L./libraries/lib -lglfw3_mt.lib -luser32.lib -lgdi32.lib -lshell32.lib