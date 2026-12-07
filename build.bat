@echo off

clang 1-texture.cpp glad.c -o ./build/main.exe -I./libraries/includes -L./libraries/lib -lglfw3_mt.lib -luser32.lib -lgdi32.lib -lshell32.lib