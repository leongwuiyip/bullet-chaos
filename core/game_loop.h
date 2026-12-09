#ifndef GAME_LOOP_H
#define GAME_LOOP_H

#include "game_data.h"

/**
 * @brief Updates game logic and states
 * 
 * @param game 
 */
void update_game(game_data& game);

/**
 * @brief Update games visual
 * 
 * @param game 
 */
void draw_game(game_data& game);

/**
 * @brief reset the game to lobby screen
 *
 * 
 * @param game 
 */
void lobby_reset(game_data& game);

/**
 * @brief load a game_file from .txt file
 * 
 * @param game 
 */
void load_game_file(game_data& game);

/**
 * @brief Save the current progression of the game
 * 
 * @param game 
 */
void save_game(game_data& game);

#endif