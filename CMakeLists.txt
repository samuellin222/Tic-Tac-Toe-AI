cmake_minimum_required(VERSION 4.3)
project(Project_Menace_AI C)

set(CMAKE_C_STANDARD 11)

add_executable(Project_Menace_AI
        config.h
        board.h
        board.c
        matchbox.h
        matchbox.c
        bot.c
        bot.h
        memory.h
        memory.c
        game.h
        game.c
        main.c)
