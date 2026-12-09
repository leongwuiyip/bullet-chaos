#include "npc.h"
#include "../../core/game_data.h"
#include <iostream>
#include <fstream>
#include <sstream>


using namespace std;

/**
 * @brief Loads dialogues from a text file and store it in a dynamic array
 * 
 */
void load_dialogue(npc_data& npc, string file_name)
{
    string temp;

    // Read from the text file
    ifstream DialogueFile(file_name);

    if(!DialogueFile.is_open())
    {
        write_line("Error opening dialogue file");
    }
    else
    {
        while (getline (DialogueFile, temp)) 
        {
            npc.dialogues.push_back(temp);
        }
    }
    

    // Close the file
    DialogueFile.close();
}

/**
 * @brief Initialise a npc based on argument provided
 * 
 * @param colour 
 * @param text_file_name 
 * @param position 
 * @return npc_data 
 */
npc_data new_npc(color colour, string text_file_name, point_2d position)
{
    npc_data result;
    result.colour = colour;
    result.dialogue_line = 0;
    load_dialogue(result, text_file_name);
    result.is_talking = false;
    result.shape.radius = 10;
    result.shape.center = position;
    return result;
}

/**
 * @brief Update a specific npc and handle which line is supposed to be outputted
 * 
 * @param npc 
 * @param player 
 */
void update_npc(npc_data& npc, const player_data& player)
{
    double dist = point_point_distance(npc.shape.center, player.shape.center);
    if(!npc.is_talking && dist < 100 && key_typed(E_KEY))
    {
        npc.is_talking = true;
    }
    else if(npc.is_talking && key_typed(E_KEY) && dist < 100)
    {
        npc.dialogue_line++;
        if(npc.dialogue_line >= npc.dialogues.size())
        {
            npc.dialogue_line = 0;
            npc.is_talking = false;
        }
    }
    else if(dist > 110)
    {
        npc.is_talking = false;
        npc.dialogue_line = 0;
    }
}


/**
 * @brief Reads a csv file and load thedatas about npc in the game
 * 
 * @param game 
 */
void load_npc_from_files(dynamic_array<npc_data>* npc_list)
{
    string npc_csv;

    // Read from the text file
    ifstream DialogueFile("entities/npc/assets/npc.csv");

    if(!DialogueFile.is_open())
    {
        write_line("Error opening dialogue file");
    }
    else
    {
        while (getline(DialogueFile, npc_csv))
        {
            if(npc_csv.empty())
            {
                continue;
            } 

            istringstream iss(npc_csv); //Creating a string stream

            npc_data result;            
            result.is_talking = false;
            result.dialogue_line = 0;


            string temp_reader;
            getline(iss, temp_reader, ',');
            result.map_x = stoi(temp_reader);
            getline(iss, temp_reader, ',');
            result.map_y = stoi(temp_reader);

            getline(iss, result.name, ',');

            getline(iss, temp_reader, ',');
            result.shape.center.x = stoi(temp_reader);

            getline(iss, temp_reader, ',');
            result.shape.center.y = stoi(temp_reader);

            getline(iss, temp_reader, ',');
            result.shape.radius = stoi(temp_reader);

            int r, g, b;

            getline(iss, temp_reader, ',');
            r = stoi(temp_reader);

            getline(iss, temp_reader, ',');
            g = stoi(temp_reader);

            getline(iss, temp_reader, ',');
            b = stoi(temp_reader);

            result.colour = rgba_color(r, g, b, 255);
            
            getline(iss, temp_reader, ',');

            if (temp_reader.length() > 0 && temp_reader[temp_reader.length() - 1] == '\r') 
            {
                temp_reader = temp_reader.substr(0, temp_reader.length() - 1);
            }

            load_dialogue(result, temp_reader);
            
            add_dynamic_array(npc_list, result);
        }
    }
    

    // Close the file
    DialogueFile.close();
}

