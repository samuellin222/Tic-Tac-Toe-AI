
#include <stdio.h>


#include "board.h"
#pragma warning(disable: 4996)
/**
 * @brief Displays the current game board in the console.
 *
 * @param board The game board to display.
 */
void Show_Board(Board board)
{
    printf("\n");

    for (int row = 0; row < MAX_ROW; row++) {

        for (int col = 0; col < MAX_COLUMN; col++) {

            char symbol = ' ';

            if (board[row][col] == X) {
                symbol = 'X';
            }
            else if (board[row][col] == O) {
                symbol = 'O';
            }

            printf(" %c ", symbol);

            if (col < MAX_COLUMN - 1) {
                printf("|");
            }
        }

        printf("\n");

        if (row < MAX_ROW - 1) {
            printf("---+---+---\n");
        }
    }

    printf("\n");
}


/**
 * @brief Checks whether a player has won the game.
 *
 * Checks the row, column and diagonals associated with
 * the last move.
 *
 * @param board The current game board.
 * @param turn The player to check.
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
)
{
    if (row < 0 || row >= MAX_ROW ||
        col < 0 || col >= MAX_COLUMN) {
        return 0;
    }

    GridValue symbol = (turn == BOT_X) ? X : O;

    // Check row
    int won = 1;

    for (int c = 0; c < MAX_COLUMN; c++) {

        if (board[row][c] != symbol) {
            won = 0;
            break;
        }
    }

    if (won) {
        return 1;
    }

    // Check column
    won = 1;

    for (int r = 0; r < MAX_ROW; r++) {

        if (board[r][col] != symbol) {
            won = 0;
            break;
        }
    }

    if (won) {
        return 1;
    }

    // Check main diagonal
    if (row == col) {

        won = 1;

        for (int i = 0; i < MAX_ROW; i++) {

            if (board[i][i] != symbol) {
                won = 0;
                break;
            }
        }

        if (won) {
            return 1;
        }
    }

    // Check secondary diagonal
    if (row + col == MAX_ROW - 1) {

        won = 1;

        for (int i = 0; i < MAX_ROW; i++) {

            if (board[i][MAX_COLUMN - 1 - i] != symbol) {
                won = 0;
                break;
            }
        }

        if (won) {
            return 1;
        }
    }

    return 0;
}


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
)
{
    for (int row = 0; row < MAX_ROW; row++) {

        for (int col = 0; col < MAX_COLUMN; col++) {

            if (board1[row][col] != board2[row][col]) {
                return 0;
            }
        }
    }

    return 1;
}


/**
 * @brief Reverses the values of a game board.
 *
 * Exchanges X and O while keeping empty cells unchanged.
 *
 * @param old_board Original board.
 * @param new_board Destination board.
 */
void Reverse_Board(
    const Board old_board,
    Board new_board
)
{
    for (int row = 0; row < MAX_ROW; row++) {

        for (int col = 0; col < MAX_COLUMN; col++) {

            if (old_board[row][col] == X) {
                new_board[row][col] = O;
            }
            else if (old_board[row][col] == O) {
                new_board[row][col] = X;
            }
            else {
                new_board[row][col] = EMPTY;
            }
        }
    }
}
