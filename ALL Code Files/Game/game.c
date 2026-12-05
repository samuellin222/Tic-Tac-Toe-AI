#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "../Board//board.h"
#include "../Bot/bot.h"
#include "../Matchbox/matchbox.h"

#pragma warning(disable: 4996)

#define MAX_CHANCE 1000

/**
 * @brief Runs a complete game between the bot and the human player.
 *
 * Initializes an empty board, randomly selects the starting player,
 * and alternates between the bot and the human until the game ends.
 *
 * The bot selects its moves using its MatchBox memory.
 * The human enters coordinates through standard input.
 *
 * Before each human move, the current board is reversed and stored
 * in the bot's memory to record the corresponding MatchBox and move.
 *
 * The function also checks for winning conditions and draws.
 *
 * @param bot Pointer to the bot containing its memory and game history.
 * @param result Pointer to the variable storing the final game result.
 * @param human_moves Pointer to the structure storing the human's moves
 *                    and corresponding game history.
 *
 * @return None.
 */
void Match_UP(
    Bot *bot,
    Result *result,
    Human_Game_Moves *human_moves
)
{
    Board game_board = { EMPTY };

    bot->nb_current_game_moves = 0;
    human_moves->nb_current_game_moves = 0;

    Turn turn = (rand() % 2 == 0) ? BOT_X : HUMAN_O;

    printf("Starting player: %s\n",
        turn == BOT_X ? "Bot" : "Human"
    );

    Show_Board(game_board);

    int human_row, human_col;
    int total_turns = 0;

    while (1) {

        if (turn == BOT_X) {

            int won = Bot_Play_AND_WON(bot, game_board);

            if (won == 1) {

                *result = BOT_WON;
                break;
            }

            turn = HUMAN_O;
        }

        else {

            printf("Player (row column, 1-3): ");

            char line[100];
            int input_result;

            if (fgets(line, sizeof(line), stdin) == NULL) {

                *result = DRAW;
                return;
            }

            input_result = sscanf(
                line,
                "%d %d",
                &human_row,
                &human_col
            );

            if (input_result != 2) {

                printf("Please enter two numbers, for example: 2 3\n");
                continue;
            }

            if (human_row < 1 || human_row > MAX_ROW ||
                human_col < 1 || human_col > MAX_COLUMN) {

                printf("Coordinates must be between 1 and 3.\n");
                continue;
            }

            human_row--;
            human_col--;

            if (game_board[human_row][human_col] != EMPTY) {

                printf("This cell is already occupied. Try again.\n");
                continue;
            }

            // Record the board before the human move
            int human_index = human_moves->nb_current_game_moves;

            if (human_index < MAX_TURNS_OF_PER_PLAYERS) {

                Board reversed_board;
                Reverse_Board(game_board, reversed_board);

                for (int row = 0; row < MAX_ROW; row++) {

                    for (int col = 0; col < MAX_COLUMN; col++) {

                        human_moves->board[human_index][row][col] =
                            reversed_board[row][col];
                    }
                }

                int matchbox_index = -1;

                // Find or create the corresponding MatchBox
                Find_MatchBox(
                    bot,
                    reversed_board,
                    &matchbox_index
                );

                if (matchbox_index == -1 &&
                    bot->nb_match_boxes < NB_OF_ALL_POSSIBILITIES) {

                    matchbox_index = bot->nb_match_boxes;

                    Add_MatchBox_In_Memory(
                        &bot->memory[matchbox_index],
                        reversed_board
                    );

                    bot->nb_match_boxes++;
                }

                int choice_index = -1;

                if (matchbox_index != -1) {

                    choice_index = Find_Choice(
                        &bot->memory[matchbox_index],
                        human_row,
                        human_col
                    );
                }

                human_moves->current_game_history[human_index].matchbox_index =
                    matchbox_index;

                human_moves->current_game_history[human_index].choice_index =
                    choice_index;

                human_moves->nb_current_game_moves++;
            }

            // Execute human move
            game_board[human_row][human_col] = O;

            Show_Board(game_board);

            if (Check_If_Winner(
                game_board,
                HUMAN_O,
                human_row,
                human_col
            )) {

                printf("You win!\n");

                *result = HUMAIN_WON;
                break;
            }

            turn = BOT_X;
        }

        total_turns++;

        if (total_turns >= MAX_TURNS_OF_ALL_PLAYERS) {

            *result = DRAW;

            printf("It's a draw!\n");
            break;
        }

        // Check whether the board is full
        int filled_cells = 0;

        for (int row = 0; row < MAX_ROW; row++) {

            for (int col = 0; col < MAX_COLUMN; col++) {

                if (game_board[row][col] != EMPTY) {
                    filled_cells++;
                }
            }
        }

        if (filled_cells == MAX_GRID) {

            *result = DRAW;

            printf("It's a draw!\n");
            break;
        }
    }
}

/**
 * @brief Updates the bot's memory according to the game result.
 *
 * Determines whether the game ended in a win, loss, or draw.
 *
 * If the game is a draw, asks the user whether the bot should
 * receive a reward for its moves.
 *
 * Calls Learn_From_Moves separately for the bot and the human
 * to update the probabilities associated with their decisions.
 *
 * @param bot Pointer to the bot containing its MatchBox memory.
 * @param result Pointer to the final game result.
 * @param human_moves Pointer to the structure containing the human's
 *                    game history.
 *
 * @return None.
 */
void Learn_From_Result(
    Bot *bot,
    Result *result,
    Human_Game_Moves *human_moves
)
{
    int reward_draw = 0;

    if (*result == DRAW) {

        printf("It's a draw! Reward for the draw? If yes, type 1: ");

        if (scanf("%d", &reward_draw) != 1) {
            reward_draw = 0;
        }

        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }

    Learn_From_Moves(
        bot,
        bot->current_game_history,
        bot->nb_current_game_moves,
        *result,
        BOT_X,
        reward_draw
    );

    Learn_From_Moves(
        bot,
        human_moves->current_game_history,
        human_moves->nb_current_game_moves,
        *result,
        HUMAN_O,
        reward_draw
    );
}

/**
 * @brief Updates move probabilities based on the game outcome.
 *
 * Iterates through the recorded moves and updates the probability
 * of each selected move according to whether the player won,
 * lost, or drew.
 *
 * Learning rules:
 * - Win: Increases the probability of the selected moves.
 * - Loss: Decreases the probability of the selected moves.
 * - Draw: Increases probabilities if a draw reward is enabled.
 *
 * The last move receives special treatment:
 * - Winning last move: Receives a larger probability increase.
 * - Losing last move: Its probability is set to zero.
 *
 * Invalid MatchBox or choice indexes are ignored.
 *
 * @param bot Pointer to the bot containing its MatchBox memory.
 * @param history Array containing the recorded moves of the player.
 * @param nb_moves Number of moves stored in the history.
 * @param result Final result of the game.
 * @param player Player whose moves are being evaluated (BOT_X or HUMAN_O).
 * @param reward_draw Indicates whether moves should be rewarded after a draw.
 *                    1 enables the reward, 0 disables it.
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
)
{
    for (int i = 0; i < nb_moves; i++) {

        GameMove move = history[i];

        int matchbox_index = move.matchbox_index;
        int choice_index = move.choice_index;

        // Validate indexes
        if (matchbox_index < 0 ||
            matchbox_index >= bot->nb_match_boxes) {
            continue;
        }

        MatchBox *match_box = &bot->memory[matchbox_index];

        if (choice_index < 0 ||
            choice_index >= match_box->nb_choices) {
            continue;
        }

        int is_last_move = (i == nb_moves - 1);

        int won = (player == BOT_X && result == BOT_WON) ||
                  (player == HUMAN_O && result == HUMAIN_WON);

        int lost = (player == BOT_X && result == HUMAIN_WON) ||
                   (player == HUMAN_O && result == BOT_WON);

        // Update move probability
        if (won) {

            if (is_last_move) {
                if (match_box->chances[choice_index] < MAX_CHANCE) {
                    match_box->chances[choice_index] += 100;

                    if (match_box->chances[choice_index] > MAX_CHANCE) {
                        match_box->chances[choice_index] = MAX_CHANCE;
                    }
                }
            }
            else {
                match_box->chances[choice_index] += 3;
            }
        }

        else if (lost) {

            if (is_last_move) {
                match_box->chances[choice_index] = 0;
            }
            else if (match_box->chances[choice_index] > 0) {
                match_box->chances[choice_index]--;
            }
        }
        else {
            if (reward_draw == 1) {
                match_box->chances[choice_index] += 3;
            }
        }
    }
}
