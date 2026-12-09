#include "splashkit.h"
#include "game_data.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

/**
 * @brief Load sound effects into game
 * 
 */
void load_resources()
{
    load_sound_effect("Boss Hit", "core/sounds/boss_hit.wav");
    load_sound_effect("Boss Charge", "core/sounds/boss_charging.wav");
    load_sound_effect("Player Hit", "core/sounds/player_hit.wav");
    load_sound_effect("Player Shoot", "core/sounds/player_shoot.wav");
    load_sound_effect("Boss Phase", "core/sounds/boss_change_phase.wav");
    load_sound_effect("Player Skill", "core/sounds/player_skill.wav");

    load_music("Town Music", "core/sounds/town_music.mp3");
    load_music("Battle 1", "core/sounds/battle_theme_1.mp3");
    load_music("Battle 2", "core/sounds/battle_theme_2.wav");
    load_music("Battle 3", "core/sounds/battle_theme_3.wav");
    load_music("Battle 4", "core/sounds/battle_theme_4.wav");
}

/**
 * @brief clean up memory
 * 
 */
void free_resources(game_data& game)
{
    free_all_music();
    free_all_sound_effects();

    free_dynamic_array(game.npc);
}

/**
 * @brief Loads a csv files of portal data and store it in the game_data
 * 
 */
void load_portals(dynamic_array<portal_data>* list)
{
    string portal_csv;

    // Read from the text file
    ifstream PortalFile("core/portal.csv");

    if(!PortalFile.is_open())
    {
        write_line("Error opening portal file");
    }
    else
    {
        string header;
        getline(PortalFile, header);
        while (getline(PortalFile, portal_csv))
        {
            if(portal_csv.empty())
            {
                continue;
            } 

            istringstream iss(portal_csv); //Creating a string stream

            portal_data result;


            string temp_reader;
            getline(iss, temp_reader, ',');
            result.source_map_x = stoi(temp_reader);
            getline(iss, temp_reader, ',');
            result.source_map_y = stoi(temp_reader);

            int x, y, width, height;

            getline(iss, temp_reader, ',');
            x = stoi(temp_reader);
            getline(iss, temp_reader, ',');
            y = stoi(temp_reader);
            getline(iss, temp_reader, ',');
            width = stoi(temp_reader);
            getline(iss, temp_reader, ',');
            height = stoi(temp_reader);

            result.trigger_zone = rectangle_from(x, y, width, height);

            getline(iss, temp_reader, ',');
            result.dest_map_x = stoi(temp_reader);
            getline(iss, temp_reader, ',');
            result.dest_map_y = stoi(temp_reader);

            double spawn_x;
            getline(iss, temp_reader, ',');
            spawn_x = stoi(temp_reader);
            getline(iss, temp_reader); // Read rest of line
            if (!temp_reader.empty() && temp_reader.back() == '\r') 
            {
                temp_reader.pop_back(); 
            }
            double spawn_y = stoi(temp_reader);
            

            result.spawn_position = point_at(spawn_x, spawn_y);
            
            

            add_dynamic_array(list, result);
        }
    }
    

    // Close the file
    PortalFile.close();
}