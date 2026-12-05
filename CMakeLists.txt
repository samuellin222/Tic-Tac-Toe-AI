cmake_minimum_required(VERSION 4.3)
project(Project_Menace_AI C)

set(CMAKE_C_STANDARD 11)

add_executable(Project_Menace_AI
        "ALL Code Files/Config/config.h"
        "ALL Code Files/Board/board.h"
        "ALL Code Files/Board/board.c"
        "ALL Code Files/Matchbox/matchbox.h"
        "ALL Code Files/Matchbox/matchbox.c"
        "ALL Code Files/Bot/bot.c"
        "ALL Code Files/Bot/bot.h"
        "ALL Code Files/Memory/memory.h"
        "ALL Code Files/Memory/memory.c"
        "ALL Code Files/Game/game.h"
        "ALL Code Files/Game/game.c"
        "ALL Code Files/main.c")
