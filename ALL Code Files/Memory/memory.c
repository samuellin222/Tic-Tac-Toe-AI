/**
 * @file memory.c
 * @brief Handles loading and saving the bot's learning memory.
 *
 * This file contains the functions responsible for storing
 * the bot's MatchBoxes in a binary file and retrieving them.
 */

#include <stdio.h>

#include "memory.h"
#pragma warning(disable: 4996)


/**
 * @brief Loads the bot's memory from a binary file.
 *
 * Reads the number of stored MatchBoxes and restores them
 * into the bot's memory.
 *
 * If the file cannot be opened or its content is invalid,
 * the bot's MatchBox count is reset to zero.
 *
 * @param bot Pointer to the bot whose memory will be loaded.
 * @param filename Name or path of the file to read.
 *
 * @return 1 if the memory was successfully loaded, otherwise 0.
 */
int Load_Memory(Bot *bot, const char *filename)
{
    FILE *file = fopen(filename, "rb");

    if (file == NULL) {

        bot->nb_match_boxes = 0;
        return 0;
    }

    int count;

    // Read the number of MatchBoxes
    if (fread(&count, sizeof(int), 1, file) != 1 ||
        count < 0 ||
        count > NB_OF_ALL_POSSIBILITIES) {

        fclose(file);
        bot->nb_match_boxes = 0;

        return 0;
    }

    // Read MatchBoxes
    if (fread(
        bot->memory,
        sizeof(MatchBox),
        count,
        file
    ) != (size_t)count) {

        fclose(file);
        bot->nb_match_boxes = 0;

        return 0;
    }

    bot->nb_match_boxes = count;

    fclose(file);

    return 1;
}


/**
 * @brief Saves the bot's memory into a binary file.
 *
 * Writes the number of stored MatchBoxes followed by
 * the MatchBoxes themselves.
 *
 * The file is opened in binary write mode, replacing
 * its previous contents.
 *
 * @param bot Pointer to the bot whose memory will be saved.
 * @param filename Name or path of the file to create or overwrite.
 *
 * @return 1 if the memory was successfully saved, otherwise 0.
 */
int Save_Memory(const Bot *bot, const char *filename)
{
    FILE *file = fopen(filename, "wb");

    if (file == NULL) {

        printf("Error: Could not open memory file.\n");
        return 0;
    }

    // Save the number of MatchBoxes
    if (fwrite(
        &bot->nb_match_boxes,
        sizeof(int),
        1,
        file
    ) != 1) {

        fclose(file);
        return 0;
    }

    // Save MatchBoxes
    if (fwrite(
        bot->memory,
        sizeof(MatchBox),
        bot->nb_match_boxes,
        file
    ) != (size_t)bot->nb_match_boxes) {

        fclose(file);
        return 0;
    }

    if (fclose(file) != 0) {
        return 0;
    }

    return 1;
}