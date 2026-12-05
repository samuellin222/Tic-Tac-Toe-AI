/**
 * @file matchbox.c
 * @brief Handles MatchBox creation, search, rotation and move identification.
 *
 * This file contains the functions used to manage the bot's MatchBox memory.
 * It also allows the bot to recognize rotated board configurations,
 * reducing the number of situations it needs to learn.
 */

#include "matchbox.h"
#include "../Board/board.h"

/**
 * @brief Searches for a MatchBox corresponding to a given board.
 *
 * Checks the four possible board rotations to find an existing
 * MatchBox in the bot's memory.
 *
 * If a matching configuration is found, the MatchBox is rotated
 * back to the original board orientation before being returned.
 *
 * @param bot Pointer to the bot containing its MatchBox memory.
 * @param board Board configuration to search for.
 * @param index Pointer to store the index of the matching MatchBox.
 *
 * @return The matching MatchBox in the original board orientation.
 *         Returns an empty MatchBox if no match is found.
 */
MatchBox Find_MatchBox(const Bot *bot, Board board, int *index)
{
    *index = -1;

    MatchBox rotated_match_box;
    rotated_match_box.nb_choices = 0;

    // Copy the board
    for (int row = 0; row < MAX_ROW; row++) {
        for (int col = 0; col < MAX_COLUMN; col++) {
            rotated_match_box.board[row][col] = board[row][col];
        }
    }

    // Check the 4 possible rotations
    for (int rotation = 0; rotation < 4; rotation++) {

        for (int i = 0; i < bot->nb_match_boxes; i++) {

            if (Compare_Board(
                rotated_match_box.board,
                bot->memory[i].board
            )) {

                MatchBox result = bot->memory[i];

                // Restore the original board orientation
                for (int r = 0; r < (4 - rotation) % 4; r++) {
                    result = Rotate_MatchBox(&result);
                }

                *index = i;
                return result;
            }
        }

        rotated_match_box = Rotate_MatchBox(&rotated_match_box);
    }

    // No MatchBox found
    MatchBox not_found = {0};

    return not_found;
}


/**
 * @brief Finds the index of a move inside a MatchBox.
 *
 * Searches for a move using its row and column coordinates.
 *
 * @param match_box Pointer to the MatchBox containing the available moves.
 * @param row Row coordinate of the move.
 * @param col Column coordinate of the move.
 *
 * @return Index of the matching move, or -1 if it is not found.
 */
int Find_Choice(
    const MatchBox *match_box,
    int row,
    int col
)
{
    for (int i = 0; i < match_box->nb_choices; i++) {

        if (match_box->choices[i][0] == row &&
            match_box->choices[i][1] == col) {

            return i;
        }
    }

    return -1;
}


/**
 * @brief Initializes a MatchBox using a given board configuration.
 *
 * Copies the board and identifies all empty cells.
 * Each empty cell becomes an available move with an initial
 * probability of 3.
 *
 * @param match_box Pointer to the MatchBox to initialize.
 * @param board_to_copy Board configuration to store.
 */
void Add_MatchBox_In_Memory(
    MatchBox *match_box,
    const Board board_to_copy
)
{
    match_box->nb_choices = 0;

    for (int row = 0; row < MAX_ROW; row++) {

        for (int col = 0; col < MAX_COLUMN; col++) {

            match_box->board[row][col] =
                board_to_copy[row][col];

            if (board_to_copy[row][col] == EMPTY) {

                int choice_index = match_box->nb_choices;

                match_box->choices[choice_index][0] = row;
                match_box->choices[choice_index][1] = col;

                match_box->chances[choice_index] = 3;

                match_box->nb_choices++;
            }
        }
    }
}


/**
 * @brief Rotates a MatchBox 90 degrees clockwise.
 *
 * Rotates both the board configuration and the coordinates
 * of all available moves.
 *
 * The probability associated with each move is preserved.
 *
 * @param old_match_box Pointer to the original MatchBox.
 *
 * @return A new MatchBox containing the rotated configuration.
 */
MatchBox Rotate_MatchBox(const MatchBox *old_match_box)
{
    MatchBox new_match_box;
    new_match_box.nb_choices = old_match_box->nb_choices;

    // Rotate board 90 degrees
    for (int l = 0; l < MAX_ROW; l++) {
        for (int c = 0; c < MAX_COLUMN; c++) {
            new_match_box.board[l][c] =
                old_match_box->board[MAX_COLUMN - c - 1][l];
        }
    }

    // Rotate choices too
    for (int i = 0; i < old_match_box->nb_choices; i++) {

        int old_row = old_match_box->choices[i][0];
        int old_col = old_match_box->choices[i][1];

        new_match_box.choices[i][0] = old_col;
        new_match_box.choices[i][1] = MAX_ROW - 1 - old_row;

        new_match_box.chances[i] = old_match_box->chances[i];
    }

    return new_match_box;
}