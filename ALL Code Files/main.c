#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "Config/config.h"
#include "Game/game.h"
#include "Memory/memory.h"

#pragma warning(disable: 4996)

int main(void)
{
    srand((unsigned int)time(NULL));

    // Initialize bot
    Bot bot;

    bot.nb_match_boxes = 0;
    bot.nb_current_game_moves = 0;

    bot.memory = calloc(
        NB_OF_ALL_POSSIBILITIES,
        sizeof(MatchBox)
    );

    if (bot.memory == NULL) {

        printf("Memory allocation failed.\n");
        return 1;
    }

    // Initialize human history
    Human_Game_Moves human_moves;

    human_moves.nb_current_game_moves = 0;

    Result result;

    int nb_game = 1;

    // Load previous AI memory
    if (Load_Memory(&bot, "../Saved Files/BOT1_memory.dat")) {

        printf(
            "Bot memory loaded: %d MatchBoxes.\n",
            bot.nb_match_boxes
        );
    }
    else {

        printf("No valid saved memory found. Starting from scratch.\n");
    }

    char commande[20];

    // Game loop
    do {

        printf("\nGame %d\n", nb_game);

        Match_UP(
            &bot,
            &result,
            &human_moves
        );

        // AI learning
        Learn_From_Result(
            &bot,
            &result,
            &human_moves
        );

        // Save AI memory
        if (Save_Memory(&bot, "BOT1_memory.dat")) {

            printf("Bot memory saved!\n");
        }

        else {

            printf("Error saving bot memory.\n");
        }

        printf("\nEnter EXIT to quit or any other word to play again: ");

        if (fgets(commande, sizeof(commande), stdin) == NULL) {
            break;
        }

        // Remove newline
        commande[strcspn(commande, "\n")] = '\0';

        if (strcmp(commande, "EXIT") == 0) {
            break;
        }

        nb_game++;

    } while (1);

    // Free allocated memory
    free(bot.memory);

    printf("Goodbye!\n");

    return 0;
}
