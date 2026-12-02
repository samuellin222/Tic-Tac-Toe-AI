/**
 * @file bot.c
 * @brief Handles the bot's decision-making and gameplay.
 *
 * Contains the functions responsible for selecting moves,
 * executing them and checking winning conditions.
 */

#include <stdio.h>
#include <stdlib.h>

#include "bot.h"
#include "board.h"
#include "matchbox.h"


/**
 * @brief Selects a move using weighted random selection.
 *
 * Each available move has a probability represented by its
 * associated chance value.
 *
 * If all moves have zero probability, a random move is selected.
 *
 * @param match_box MatchBox containing the available moves and their probabilities.
 *
 * @return Index of the selected move, or -1 if no move is available.
 */
int Choose_Move(const MatchBox *match_box)
{
    if (match_box->nb_choices <= 0) {
        return -1;
    }

    int total = 0;

    // Calculate total probability
    for (int i = 0; i < match_box->nb_choices; i++) {

        if (match_box->chances[i] > 0) {
            total += match_box->chances[i];
        }
    }

    // All moves have zero probability
    if (total <= 0) {
        return rand() % match_box->nb_choices;
    }

    // Weighted random selection
    int random = rand() % total;

    for (int i = 0; i < match_box->nb_choices; i++) {

        if (match_box->chances[i] > 0) {

            if (random < match_box->chances[i]) {
                return i;
            }

            random -= match_box->chances[i];
        }
    }

    return -1;
}


/**
 * @brief Makes the bot play one move and checks if it wins.
 *
 * Searches for the current board configuration in the bot's memory.
 * If the configuration does not exist, a new MatchBox is created.
 *
 * The bot then selects a move, records its decision,
 * updates the game board and checks for a victory.
 *
 * @param bot Pointer to the bot containing its memory and game history.
 * @param game_board Current game board.
 *
 * @return 1 if the bot wins, otherwise 0.
 */
int Bot_Play_AND_WON(Bot *bot, Board game_board)
{
    int found_index = -1;

    MatchBox found_match_box =
        Find_MatchBox(bot, game_board, &found_index);

    // Create a new MatchBox if necessary
    if (found_index == -1) {

        if (bot->nb_match_boxes >= NB_OF_ALL_POSSIBILITIES) {
            printf("Bot memory is full.\n");
            return 0;
        }

        found_index = bot->nb_match_boxes;

        Add_MatchBox_In_Memory(
            &bot->memory[found_index],
            game_board
        );

        found_match_box = bot->memory[found_index];

        bot->nb_match_boxes++;
    }

    int choice_index = Choose_Move(&found_match_box);

    if (choice_index < 0 ||
        choice_index >= found_match_box.nb_choices) {

        printf("No valid move available for the bot.\n");
        return 0;
    }

    // Record the bot's decision
    if (bot->nb_current_game_moves < MAX_TURNS_OF_ALL_PLAYERS) {

        int current_game_index = bot->nb_current_game_moves;

        bot->current_game_history[current_game_index].matchbox_index =
            found_index;

        bot->current_game_history[current_game_index].choice_index =
            choice_index;

        bot->nb_current_game_moves++;
    }

    // Execute the selected move
    int row = found_match_box.choices[choice_index][0];
    int col = found_match_box.choices[choice_index][1];

    game_board[row][col] = X;

    printf("Bot:\n");
    Show_Board(game_board);

    if (Check_If_Winner(game_board, BOT_X, row, col)) {

        printf("Bot wins!\n");
        return 1;
    }

    return 0;
}