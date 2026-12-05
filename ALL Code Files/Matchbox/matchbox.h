/**
* @file matchbox.h
 * @brief Function declarations for MatchBox management.
 *
 * Contains the functions used to search, create, identify
 * and rotate MatchBoxes.
 */

#pragma once

#include "../Bot/bot.h"

/**
 * @brief Searches for an existing MatchBox in the bot's memory.
 *
 * Checks all four possible board rotations.
 *
 * @param bot Pointer to the bot.
 * @param board Board configuration to search for.
 * @param index Pointer to store the matching MatchBox index.
 *
 * @return Matching MatchBox, or an empty MatchBox if not found.
 */
MatchBox Find_MatchBox(
    const Bot *bot,
    Board board,
    int *index
);


/**
 * @brief Finds a move using its coordinates.
 *
 * @param match_box Pointer to the MatchBox.
 * @param row Row coordinate.
 * @param col Column coordinate.
 *
 * @return Index of the move, or -1 if not found.
 */
int Find_Choice(
    const MatchBox *match_box,
    int row,
    int col
);


/**
 * @brief Initializes a MatchBox from a board configuration.
 *
 * Identifies all empty cells and initializes their probabilities.
 *
 * @param match_box Pointer to the MatchBox to initialize.
 * @param board_to_copy Board configuration to copy.
 */
void Add_MatchBox_In_Memory(
    MatchBox *match_box,
    const Board board_to_copy
);


/**
 * @brief Rotates a MatchBox 90 degrees clockwise.
 *
 * Rotates the board and all available move coordinates
 * while preserving their associated probabilities.
 *
 * @param old_match_box Pointer to the original MatchBox.
 *
 * @return A new rotated MatchBox.
 */
MatchBox Rotate_MatchBox(const MatchBox *old_match_box);