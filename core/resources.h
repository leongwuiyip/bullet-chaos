#ifndef RESOURCES_H
#define RESOURCES_H

/**
 * @brief Load sound effects into game
 * 
 */
void load_resources();

/**
 * @brief clean up memory
 * 
 */
void free_resources(game_data& game);

/**
 * @brief Loads a csv files of portal data and store it in the game_data
 * 
 */
void load_portals(dynamic_array<portal_data>* list);

#endif