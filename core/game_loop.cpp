#include "splashkit.h"
#include "game_loop.h"
#include "game_data.h"
#include "../entities/player/player.h"
#include "../entities/enemies/enemy_mechanism.h"
#include "../mechanics/game_mechanism.h"
#include "game_constants.h"
#include "../ui/game_gui.h"
#include "resources.h"
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

/**
 * @brief Initialise new game
 * 
 * @return game_data 
 */
game_data new_game()
{
    game_data game;
    game.player = new_player();
    game.boss = new_boss();
    game.state = START;
    game.previous_state = START;
    game.player.shape.center.x = SCREEN_WIDTH / 2;
    game.player.shape.center.y = SCREEN_HEIGHT / 2;

    game.can_switch_class = true;
    game.debug_mode = false;

    game.boss_1_defeated = false;
    game.boss_2_defeated = false;
    game.boss_3_defeated = false;

    game.npc = new_dynamic_array<npc_data>(10);
    load_npc_from_files(game.npc);
    game.current_map_x = 0;
    game.current_map_y = 0;
    game.portals = new_dynamic_array<portal_data>(10);
    load_portals(game.portals);

    return game;
}

/**
 * @brief Update the combat aspects (boss, player, bullet)
 * 
 * @param game 
 */
void update_combat(game_data& game)
{
    update_player(game.player, true);

    //If boss is still alive, update it and check whether it is hit
    if(game.boss.hp > 0)
    {
        update_boss(game.boss, game.player);
        
        if(game.boss.type == THIRD_BOSS || (game.boss.type == FINAL_BOSS && game.boss.colour == color_yellow()))
        {
            for(int i = 0; i < game.player.player_bullet->size; i++)
            {
                if(circles_intersect(game.player.player_bullet->data[i].shape, game.boss.shape))
                {

                    double angle_to_bullet = calculate_directional_angle(game.boss.shape.center, game.player.player_bullet->data[i].shape.center);
                    double angle_diff = abs(angle_to_bullet - game.boss.current_angle);
                    while(angle_diff > M_PI)
                    {
                        angle_diff -= 2 * M_PI;
                    }
                    angle_diff = abs(angle_diff);

                    if(game.boss.stunned_timer > 0)
                    {
                        play_sound_effect("Boss Hit");
                        game.boss.hp -= game.player.player_bullet->data[i].damage * 2;
                    }
                    else if (angle_diff < M_PI / 2)
                    {
                        play_sound_effect("Boss Hit");
                        game.boss.attack_count -= game.player.player_bullet->data[i].damage;

                        if(game.boss.attack_count <= 0)
                        {
                            game.boss.stunned_timer = game.boss.stunned_duration;
                            game.boss.hp += game.boss.attack_count;
                            game.boss.attack_count =  0;
                        }
                    }
                    else
                    {
                        play_sound_effect("Boss Hit");
                        game.boss.hp -= game.player.player_bullet->data[i].damage;
                    }
                    delete_dynamic_array(game.player.player_bullet, i);
                    i--;
                }
            }
        }
        else
        {
            check_collision(game.boss, game.player.player_bullet);
        } 
        check_collision(game.player, game.boss.boss_bullet);
        if(game.boss.minions != nullptr)
        {
            for(int i = 0; i < game.boss.minions->size; i++)
            {
                check_collision(game.boss.minions->data[i], game.player.player_bullet);
                update_bullets(game.boss.minions->data[i].minion_bullets);
                check_collision(game.player, game.boss.minions->data[i].minion_bullets);
                if(game.boss.minions->data[i].hp > 0)
                {
                    
                
                    prevent_overlap(game.boss.minions->data[i], game.player);
                    prevent_overlap(game.boss.minions->data[i], game.boss);
                    for(int j = i + 1; j < game.boss.minions->size - 1; j++)
                    {
                        prevent_overlap(game.boss.minions->data[i], game.boss.minions->data[j]);
                    }
                    
                }
                else
                {
                    delete_dynamic_array<minion_data>(game.boss.minions, i);
                    i--;
                }
                
            }
        }
        prevent_overlap(game.player, game.boss);
    }

    if(game.player.player_class == MAGE && game.boss.hp > 0)
    {
        update_mage_bullets(game.player.player_bullet, game.boss);
    }

    update_bullets(game.player.player_bullet);
    update_bullets(game.boss.boss_bullet);

    //pausing the game
    if(key_typed(ESCAPE_KEY))
    {
        game.previous_state = game.state;
        pause_music();
        game.state = PAUSE;
    }

    //if allowed, able to switch class
    if(key_typed(L_KEY) && game.can_switch_class)
    {
        game.previous_state = game.state;
        game.state = CLASS_SWITCHING;
    }

    if(game.boss.hp <= 0)
    {
        switch(game.boss.type)
        {
            case FIRST_BOSS:
                game.boss_1_defeated = true;
                break;
            case SECOND_BOSS:
                game.boss_2_defeated = true;
                break;
            case THIRD_BOSS:
                game.boss_3_defeated = true;
                break;
            case FINAL_BOSS:
                break;
        }
        game.state = VICTORY;
    }

    if(game.player.hp <= 0)
    {
        game.state = GAME_OVER;
    }
}

/**
 * @brief Update the state of games
 * 
 * @param game 
 */
void update_game(game_data& game)
{
    
    if(key_typed(X_KEY))
    {
        game.debug_mode = !game.debug_mode;
    }

    switch(game.state)
    {
        case COMBAT:
            update_combat(game);
            break;
        
        case CLASS_SWITCHING:
            switch_class(game.player);
            if(key_typed(L_KEY))
            {
                game.state = game.previous_state;
            }
            break;
        
        case PAUSE:
            if(key_typed(ESCAPE_KEY))
            {
                resume_music();
                game.state = game.previous_state;
            }
            else if(key_typed(R_KEY))
            {
                game.previous_state = PAUSE;
                lobby_reset(game);
            }
            else if(key_typed(K_KEY))
            {
                save_game(game);
            }
            else if(key_typed(L_KEY))
            {
                load_game_file(game);
                if(game.current_map_x == 0 && game.current_map_y == 0)
                {
                    game.previous_state = LOBBY;
                }
            }
            break;
        case GAME_OVER:
            draw_game_over();
            if(key_typed(R_KEY))
            {
                game.previous_state = GAME_OVER;
                lobby_reset(game);
            }
            break;
        case VICTORY:
            draw_victory(game);
            if(key_typed(R_KEY))
            {
                game.previous_state = VICTORY;
                lobby_reset(game);
            }
            break;
        case LOBBY:
            draw_lobby(game);
            update_player(game.player, false);
            for(int i = 0; i < game.npc->size; i++)
            {
                if(game.current_map_x == game.npc->data[i].map_x && game.current_map_y == game.npc->data[i].map_y)
                {
                    update_npc(game.npc->data[i], game.player);
                }   
            }
            if(key_typed(L_KEY))
            {
                game.previous_state = game.state;
                game.state = CLASS_SWITCHING;
            }
            if(key_typed(ESCAPE_KEY))
            {
                game.previous_state = game.state;
                game.state = PAUSE;
            }
            if(game.player.shape.center.x >= 0 && game.player.shape.center.x <= 100 && game.player.shape.center.y >= (SCREEN_HEIGHT / 2) - 100 && game.player.shape.center.y <= (SCREEN_HEIGHT / 2) + 100) //first boss
            {
                load_boss(game.boss, FIRST_BOSS);
                game.player.shape.center.x = SCREEN_WIDTH / 2;
                game.player.shape.center.y = SCREEN_HEIGHT - 10; 

                free_dynamic_array(game.player.player_bullet);
                game.player.player_bullet = new_dynamic_array<bullet_data>(10);

                game.previous_state = LOBBY;
                stop_music();
                game.state = COMBAT;
                play_music("Battle 1", -1);
            }
            else if(game.player.shape.center.x >= (SCREEN_WIDTH / 2) - 100 && game.player.shape.center.x <= (SCREEN_WIDTH / 2) + 100 && game.player.shape.center.y >= SCREEN_HEIGHT - 100 && game.player.shape.center.y <= SCREEN_HEIGHT) //second boss
            {
                load_boss(game.boss, SECOND_BOSS);
                game.player.shape.center.x = SCREEN_WIDTH / 2;
                game.player.shape.center.y = SCREEN_HEIGHT - 10; 

                free_dynamic_array(game.player.player_bullet);
                game.player.player_bullet = new_dynamic_array<bullet_data>(10);

                game.previous_state = LOBBY;
                stop_music();
                game.state = COMBAT;
                play_music("Battle 2", -1);
            }
            else if(game.player.shape.center.x >= SCREEN_WIDTH - 100 && game.player.shape.center.x <= SCREEN_WIDTH && game.player.shape.center.y >= (SCREEN_HEIGHT / 2) - 100 && game.player.shape.center.y <= (SCREEN_HEIGHT / 2) + 100) //third boss
            {
                load_boss(game.boss, THIRD_BOSS);
                game.player.shape.center.x = SCREEN_WIDTH / 2;
                game.player.shape.center.y = SCREEN_HEIGHT - 10; 

                free_dynamic_array(game.player.player_bullet);
                game.player.player_bullet = new_dynamic_array<bullet_data>(10);

                game.previous_state = LOBBY;
                stop_music();
                game.state = COMBAT;
                play_music("Battle 3", -1);
            }
            else if(game.boss_1_defeated && game.boss_2_defeated && game.boss_3_defeated) //final boss
            {
                if(game.player.shape.center.x >= (SCREEN_WIDTH / 2) - 100 && game.player.shape.center.x <= (SCREEN_WIDTH / 2) + 100 && game.player.shape.center.y >= 0 && game.player.shape.center.y <= 100)
                {
                    load_boss(game.boss, FINAL_BOSS);
                    game.player.shape.center.x = SCREEN_WIDTH / 2;
                    game.player.shape.center.y = SCREEN_HEIGHT - 10; 

                    free_dynamic_array(game.player.player_bullet);
                    game.player.player_bullet = new_dynamic_array<bullet_data>(10);

                    game.previous_state = LOBBY;
                    stop_music();
                    game.state = COMBAT;
                    play_music("Battle 4", -1);
                }   
            }
            break;
        case START:
            draw_start();
            if(key_typed(E_KEY))
            {
                game.previous_state = START;
                lobby_reset(game);
            }
        default:
            break;
    }
}

/**
 * @brief Draw the game
 * 
 * @param game 
 */
void draw_game(game_data& game)
{
    clear_screen(color_white());

    if(game.state == COMBAT)
    {
        if(game.boss.hp > 0)
        {
            draw_enemy(game.boss);
            if(game.boss.type == SECOND_BOSS || game.boss.type == THIRD_BOSS || game.boss.type == FINAL_BOSS)
            {
                for(int i = 0; i < game.boss.minions->size; i++)
                {
                    draw_minions(game.boss.minions->data[i]);
                    draw_bullets(game.boss.minions->data[i].minion_bullets);
                }
            }
            if(game.boss.type == THIRD_BOSS)
            {
                for(int i = 0; i < game.boss.boss_bullet->size; i++)
                {
                    draw_bullets(game.boss.boss_bullet);
                }
            }
        }
        draw_player(game.player);
        draw_bullets(game.player.player_bullet);
        draw_bullets(game.boss.boss_bullet);

        //Draw the UI of the game
        draw_UI(game);

        //Visualise what's going on as developer
        if(game.debug_mode)
        {
            draw_circle(color_green(), game.player.shape);
            draw_circle(color_green(), game.boss.shape);

            //Draw attack range of first boss
            if(game.boss.hp > 0 && (game.boss.type == FIRST_BOSS || game.boss.type == FINAL_BOSS))
            {
                draw_circle(color_red(), game.boss.shape.center, game.boss.shape.radius + game.boss.attack_range);
            }

            if(game.boss.hp > game.boss.max_hp * 0.7)
            {
                draw_text("Phase: " + to_string(1), color_black(), 30, 200);
            }
            else if(game.boss.hp > game.boss.max_hp * 0.3)
            {
                draw_text("Phase: " + to_string(2), color_black(), 30, 200);
            }
            else
            {
                draw_text("Phase: " + to_string(3), color_black(), 30, 200);
            }
            draw_text("BOSS: " + to_string(game.boss.type + 1), color_black(), 30, 300);
            draw_text("Attack Pattern: " + to_string(game.boss.attack_pattern),  color_black(), 30, 350);
            draw_text("State: COMBAT", color_black(), 30, 250);

        }
    }
    else if(game.state == CLASS_SWITCHING)
    {
        draw_class_selection(game.player);
    }
    else if (game.state == PAUSE)
    {
        draw_pause();
    }
    else if(game.state == VICTORY)
    {
        draw_victory(game);
    }
    else if(game.state == GAME_OVER)
    {
        draw_game_over();
    }
    else if(game.state == START)
    {
        draw_start();
    }
    else if(game.state == LOBBY)
    {
        draw_lobby(game);
    }

    refresh_screen(60);
}

/**
 * @brief reset the game to lobby screen
 *
 * 
 * @param game 
 */
void lobby_reset(game_data& game)
{
    play_music("Town Music", -1);
    game.player.hp = game.player.max_hp;
    game.player.shape.center.x = SCREEN_WIDTH / 2;
    game.player.shape.center.y = SCREEN_HEIGHT / 2;
    game.state = LOBBY;
    game.player.skill_timer = 0;
    free_dynamic_array(game.player.player_bullet);
    game.player.player_bullet = new_dynamic_array<bullet_data>(10);
    free_dynamic_array(game.boss.boss_bullet);
    game.boss.boss_bullet = new_dynamic_array<bullet_data>(10);
}

/**
 * @brief load a game_file from .txt file
 * 
 * @param game 
 */
void load_game_file(game_data& game)
{

    // Read from the text file
    ifstream GameFile("saved_game.txt");

    if(!GameFile.is_open())
    {
        write_line("Error loading game file");
    }
    else
    {

        //get current map id
        string temp_reader;

        getline(GameFile, temp_reader);
        game.current_map_x = stoi(temp_reader);
        getline(GameFile, temp_reader);
        game.current_map_y = stoi(temp_reader);

        //get position
        getline(GameFile, temp_reader);
        game.player.shape.center.x = stod(temp_reader);
        getline(GameFile, temp_reader);
        game.player.shape.center.y = stod(temp_reader);

        //load stats
        getline(GameFile, temp_reader);
        game.player.hp = stoi(temp_reader);
        getline(GameFile, temp_reader);
        game.player.max_hp = stoi(temp_reader);
        getline(GameFile, temp_reader);
        write_line(temp_reader);
        game.player.player_class = (class_data)stoi(temp_reader);

        switch(game.player.player_class)
        {
            case KNIGHT:
                game.player.colour = color_yellow();
                break;
            case ARCHER:
                game.player.colour = color_blue();
                break;
            case MAGE:
                game.player.colour = color_purple();
                break;
        }

        //load progression
        getline(GameFile, temp_reader);
        game.boss_1_defeated = (bool)stoi(temp_reader);
        getline(GameFile, temp_reader);
        game.boss_2_defeated = (bool)stoi(temp_reader);
        getline(GameFile, temp_reader);
        game.boss_3_defeated = (bool)stoi(temp_reader);

        //game_stats
        getline(GameFile, temp_reader);
        game.can_switch_class = (bool)stoi(temp_reader);     

        // Close the file
        GameFile.close();
    }
}

/**
 * @brief Save the current progression of the game
 * 
 * @param game 
 */
void save_game(game_data& game)
{
    ofstream GameFile("saved_game.txt");

    string end1 = "\n";

    //save current map id
    GameFile << game.current_map_x << end1;
    GameFile << game.current_map_y << end1;

    //save position 
    GameFile << (double)game.player.shape.center.x << end1;
    GameFile << (double)game.player.shape.center.y << end1; 

    //save stats
    GameFile << game.player.hp << end1;
    GameFile << game.player.max_hp << end1;
    GameFile << (int)game.player.player_class << end1;

    //save progression
    GameFile << game.boss_1_defeated << end1;
    GameFile << game.boss_2_defeated << end1;
    GameFile << game.boss_3_defeated << end1;

    //game_stats
    GameFile << game.can_switch_class << end1;



    GameFile.close();
}