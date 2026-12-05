#pragma once

#include "../Config/config.h"

/**
 * @brief Makes the bot play a move and checks whether it wins.
 *
 * @param bot Pointer to the bot.
 * @param game_board Current game board.
 *
 * @return 1 if the bot wins, 0 otherwise.
 */
int Bot_Play_AND_WON(Bot *bot, Board game_board);

/**
 * @brief Selects a move using weighted random selection.
 *
 * @param match_box Pointer to the MatchBox containing available moves.
 *
 * @return Index of the selected move, or -1 if no move is available.
 */
int Choose_Move(const MatchBox *match_box);