/**
 * @file game.h
 * @brief Definitions of the game's structures and constants.
 *
 * This file contains the constants, data types and structures
 * required for the Tic-Tac-Toe game and the Matchbox AI.
 */

#pragma once

/**
 * @def MAX_ROW
 * @brief Number of rows on the game board.
 */
#define MAX_ROW 3

/**
 * @def MAX_COLUMN
 * @brief Number of columns on the game board.
 */
#define MAX_COLUMN 3

/**
 * @def NB_OF_ALL_POSSIBILITIES
 * @brief Total number of possible board configurations (3^9).
 */
#define NB_OF_ALL_POSSIBILITIES 19683

/**
 * @def MAX_GRID
 * @brief Total number of cells on the game board.
 */
#define MAX_GRID 9

/**
 * @def MAX_TURNS_OF_ALL_PLAYERS
 * @brief Maximum number of turns in a single game.
 */
#define MAX_TURNS_OF_ALL_PLAYERS 9

/**
 * @def MAX_TURNS_OF_PER_PLAYERS
 * @brief Maximum number of moves per player in a single game.
 */
#define MAX_TURNS_OF_PER_PLAYERS 5


/**
 * @enum GridValue
 * @brief Represents the possible values of a board cell.
 */
typedef enum {
    EMPTY, /**< Empty cell. */
    X,     /**< Cell occupied by X. */
    O      /**< Cell occupied by O. */
} GridValue;


/**
 * @typedef Board
 * @brief Represents the Tic-Tac-Toe board as a matrix.
 */
typedef GridValue Board[MAX_ROW][MAX_COLUMN];


/**
 * @struct GameMove
 * @brief Stores the reference to a move played by a player.
 */
typedef struct {

    int matchbox_index; /**< Index of the MatchBox in the bot's memory. */
    int choice_index;   /**< Index of the selected move within the MatchBox. */

} GameMove;


/**
 * @struct MatchBox
 * @brief Represents a board configuration and its available moves.
 *
 * Each MatchBox stores the possible moves and their selection probabilities.
 */
typedef struct {

    Board board; /**< Board configuration represented by this MatchBox. */

    int nb_choices; /**< Number of available moves in this situation. */

    int choices[MAX_GRID][2]; /**< Coordinates of available moves (row, column). */

    int chances[MAX_GRID]; /**< Selection probabilities associated with each move. */

} MatchBox;


/**
 * @struct Bot
 * @brief Represents the AI bot and its learning memory.
 *
 * The bot stores previously learned MatchBoxes and keeps track
 * of its moves during the current game.
 */
typedef struct {

    int nb_match_boxes; /**< Number of MatchBoxes stored in memory. */

    MatchBox *memory; /**< Memory containing the bot's MatchBoxes. */

    int nb_current_game_moves; /**< Number of moves played by the bot in the current game. */

    GameMove current_game_history[MAX_TURNS_OF_ALL_PLAYERS]; /**< History of the bot's moves. */

} Bot;


/**
 * @struct Human_Game_Moves
 * @brief Stores the human player's moves and encountered board configurations.
 */
typedef struct {

    Board board[MAX_TURNS_OF_PER_PLAYERS]; /**< Board states before each human move. */

    GameMove current_game_history[MAX_TURNS_OF_PER_PLAYERS]; /**< History of the human player's moves. */

    int nb_current_game_moves; /**< Number of moves played by the human in the current game. */

} Human_Game_Moves;


/**
 * @enum Turn
 * @brief Identifies the player whose turn it is.
 */
typedef enum {

    BOT_X = 1,  /**< The bot plays as X. */

    HUMAN_O = 2 /**< The human plays as O. */

} Turn;


/**
 * @enum Result
 * @brief Represents the outcome of a game.
 */
typedef enum {

    BOT_WON,    /**< The bot won the game. */

    HUMAIN_WON, /**< The human player won the game. */

    DRAW        /**< The game ended in a draw. */

} Result;