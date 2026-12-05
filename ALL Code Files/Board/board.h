/**
* @file board.h
 * @brief Functions for managing and checking the game board.
 */

#pragma once

#include "../Config/config.h"

/**
 * @brief Displays the current game board in the console.
 *
 * @param board The game board to display.
 */
void Show_Board(Board board);


/**
 * @brief Checks whether a player has won the game.
 *
 * Checks the row, column and diagonals associated with
 * the last move.
 *
 * @param board The current game board.
 * @param turn The player to check (BOT_X or HUMAN_O).
 * @param row Row index of the last move.
 * @param col Column index of the last move.
 *
 * @return 1 if the player has won, otherwise 0.
 */
int Check_If_Winner(
    const Board board,
    Turn turn,
    int row,
    int col
);


/**
 * @brief Compares two game board configurations.
 *
 * @param board1 First board to compare.
 * @param board2 Second board to compare.
 *
 * @return 1 if both boards are identical, otherwise 0.
 */
int Compare_Board(
    const Board board1,
    const Board board2
);


/**
 * @brief Reverses the values of a game board.
 *
 * Exchanges X and O while keeping empty cells unchanged.
 *
 * @param old_board Original board.
 * @param new_board Destination board containing the reversed configuration.
 */
void Reverse_Board(const Board old_board, Board new_board);