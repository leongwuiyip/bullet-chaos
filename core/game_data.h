#ifndef GAME_DATA_H
#define GAME_DATA_H

#include "../entities/player/player.h"
#include "../entities/enemies/enemy_mechanism.h"
#include "../entities/npc/npc.h"

enum game_state
{
    LOBBY,
    COMBAT,
    PAUSE,
    CLASS_SWITCHING,
    VICTORY,
    GAME_OVER,
    START
};

struct portal_data
{
    int source_map_x;
    int source_map_y;
    rectangle trigger_zone;

    int dest_map_x;
    int dest_map_y;
    point_2d spawn_position;
};

struct game_data
{
    player_data player;
    boss_data boss;

    game_state state;
    game_state previous_state;

    bool can_switch_class;
    bool debug_mode;

    bool boss_1_defeated;
    bool boss_2_defeated;
    bool boss_3_defeated;

    dynamic_array<npc_data>* npc;
    int current_map_x;
    int current_map_y;
    dynamic_array<portal_data>* portals;
};

game_data new_game();

#endif