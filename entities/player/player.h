#ifndef PLAYER_H
#define PLAYER_H

#include "splashkit.h"
#include "../../utils/dynamic_array.hpp" 
#include "../../mechanics/bullet_type.h"     
#include "../../core/game_constants.h"

struct boss_data;

enum class_data
{
    KNIGHT,
    ARCHER,
    MAGE
};

struct player_data
{
    circle shape;
    double player_speed;
    class_data player_class;
    int hp;
    int max_hp;
    int attack;
    int fire_rate;          
    int fire_rate_cooldown; 
    dynamic_array<bullet_data>* player_bullet;
    color colour;

    //Skill
    int skill_timer;
    int skill_max_cooldown;
    int skill_duration;
    bool skill_active;
};


/**
 * @brief Create new player and sets default stats (Archer)
 */
player_data new_player();

/**
 * @brief Handles Movement and Shooting 
 */
void update_player(player_data& player, bool can_shoot);

/**
 * @brief Switches the character class 
 * Updates stats and scales HP according to percentage.
 */
void switch_class(player_data& player);

/**
 * @brief spawn a bullet based on current class
 * 
 */
void player_shoot_bullet(player_data& player);

/**
 * @brief create the specific bullet data. 
 *
 */
bullet_data new_player_bullet(player_data& player);

/**
 * @brief let mage bullet tracks the boss location using the concept of vector blending
 * 
 * @param bullet_list 
 * @param boss 
 */
void update_mage_bullets(dynamic_array<bullet_data>* bullet_list, boss_data boss);

/**
 * @brief Activates the special ability for the current class (Use 'E' skill)
 * 
 * @param player 
 */
void use_skill(player_data& player);

#endif