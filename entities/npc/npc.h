#ifndef NPC_H
#define NPC_H

#include "splashkit.h"
#include "../../utils/dynamic_array.hpp"
#include <vector>

struct player_data; //forward declaration

struct npc_data
{
    string name;
    circle shape;
    color colour;
    vector<string> dialogues;
    bool is_talking;
    int dialogue_line;

    int map_x;
    int map_y;
};

/**
 * @brief Loads dialogues from a text file and store it in a dynamic array
 * 
 */
void load_dialogue(npc_data& npc, string file_name);

/**
 * @brief Initialise a npc based on argument provided
 * 
 * @param colour 
 * @param text_file_name 
 * @param position 
 * @return npc_data 
 */
npc_data new_npc(color colour, string text_file_name, point_2d position);

/**
 * @brief Update a specific npc and handle which line is supposed to be outputted
 * 
 * @param npc 
 * @param player 
 */
void update_npc(npc_data& npc, const player_data& player);


/**
 * @brief Reads a csv file and load thedatas about npc in the game
 * 
 * @param game 
 */
void load_npc_from_files(dynamic_array<npc_data>* npc_list);
#endif