#pragma once

#include "../Config/config.h"

/**
 * @brief Runs a game between the bot and the human player.
 *
 * @param bot Pointer to the bot.
 * @param result Pointer to the final game result.
 * @param human_moves Pointer to the human's game history.
 *
 * @return None.
 */
void Match_UP(
    Bot *bot,
    Result *result,
    Human_Game_Moves *human_moves
);

/**
 * @brief Updates the bot's memory using the final game result.
 *
 * @param bot Pointer to the bot.
 * @param result Pointer to the final game result.
 * @param human_moves Pointer to the human's game history.
 *
 * @return None.
 */
void Learn_From_Result(
    Bot *bot,
    Result *result,
    Human_Game_Moves *human_moves
);

/**
 * @brief Updates move probabilities according to the game outcome.
 *
 * @param bot Pointer to the bot.
 * @param history Array containing the player's recorded moves.
 * @param nb_moves Number of recorded moves.
 * @param result Final game result.
 * @param player Player whose moves are being evaluated.
 * @param reward_draw Whether moves should be rewarded after a draw.
 *
 * @return None.
 */
void Learn_From_Moves(
    Bot *bot,
    GameMove history[],
    int nb_moves,
    Result result,
    Turn player,
    int reward_draw
);
