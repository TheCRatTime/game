cmake_minimum_required(VERSION 3.10)

project(game C)

add_executable(game
  gc.c game.c screen.c objects.c main.c logic.c loop.c gen.c)
