/**
* @file memory.h
 * @brief Function declarations for bot memory management.
 *
 * Provides the functions used to save and load
 * the bot's learning data.
 */

#pragma once

#include "../Config/config.h"

/**
 * @brief Loads the bot's MatchBox memory from a binary file.
 *
 * @param bot Pointer to the bot.
 * @param filename Name or path of the file to read.
 *
 * @return 1 on success, 0 on failure.
 */
int Load_Memory(Bot *bot, const char *filename);


/**
 * @brief Saves the bot's MatchBox memory into a binary file.
 *
 * @param bot Pointer to the bot.
 * @param filename Name or path of the file to write.
 *
 * @return 1 on success, 0 on failure.
 */
int Save_Memory(const Bot *bot, const char *filename);