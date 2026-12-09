#ifndef GAME_GUI_H
#define GAME_GUI_H

#include "splashkit.h"
#include "../core/game_data.h"
#include "../entities/player/player.h"
#include "../entities/enemies/enemy_mechanism.h"
#include "../utils/dynamic_array.hpp"

/**
 * @brief Draws the player character based on their class color.
 */
void draw_player(const player_data& player);

/**
 * @brief Draws the boss if they are alive.
 */
void draw_enemy(const boss_data& boss);

/**
 * @brief Loops through the array and draws active bullets.
 */
void draw_bullets(const dynamic_array<bullet_data>* bullets);

/**
 * @brief Draws the Health Bars, Class Name, and Cooldown text.
 */
void draw_UI(const game_data& game);

/**
 * @brief Draws the Class Selection Menu text.
 */
void draw_class_selection(const player_data& player);

/**
 * @brief Draws the Pause overlay.
 */
void draw_pause();

/**
 * @brief Game Over Screen
 * 
 */
void draw_game_over();

/**
 * @brief Draw victory screen
 * 
 */
void draw_victory(const game_data& game);

/**
 * @brief Draw the lobby for the game
 * 
 */
void draw_lobby(game_data& game);

void draw_start();

/**
 * @brief Draw the minions
 * 
 * @param minion 
 */
void draw_minions(const minion_data& minion);

/**
 * @brief Draw the npc and its text box
 * 
 * @param npc 
 * @param player 
 */
void draw_npc(npc_data& npc, const player_data& player);
#endif