#ifndef ENEMY_MECHANISM_H
#define ENEMY_MECHANISM_H

#include "splashkit.h"
#include "../player/player.h"
#include "../../core/game_constants.h"

enum minion_type
{
    SPIRAL,
    CHASER,
    SHOOTER
};

struct minion_data
{
    circle shape;
    int hp;
    double base_speed;
    double horizontal_speed;
    double vertical_speed;
    color colour;
    minion_type type;
    int attack_timer;
    int attack_interval;
    double current_angle;
    double bullet_angle_step;
    dynamic_array<bullet_data>* minion_bullets;
};

enum boss_type
{
    FIRST_BOSS,
    SECOND_BOSS,
    THIRD_BOSS,
    FINAL_BOSS
};

struct boss_data
{
    boss_type type;
    circle shape;
    double hp;
    double max_hp;
    color colour;
    double attack;
    double horizontal_speed;
    double vertical_speed;
    double base_speed;
    int attack_range;
    dynamic_array<bullet_data>* boss_bullet;
    int current_phase;

    //for boss 1
    double sprint_multiplier; //how fast can he run when far away
    int charge_timer; //for charging state 
    int stunned_timer; //for stunned state
    bool is_attacking;
    int charging_duration; //scaled against difficulty
    int stunned_duration;
    int attack_pattern;
    int previous_attack_pattern;

    //boss 1 skill 2
    int attack_count;
    int max_attack_count;
    triangle second_skill_range;
    double locked_attack_angle;

    //boss 2 
    dynamic_array<minion_data>* minions;

    //boss 3
    double current_angle;
};



/**
 * @brief Create a new boss
 * Starts with Boss 1
 * 
 * @return boss_data 
 */
boss_data new_boss();

/**
 * @brief Checks the boss type and calls specific update_function
 * 
 */
void update_boss(boss_data& boss, player_data& player);

/**
 * @brief Load a specific boss into the game with all stats reset
 * 
 * @param boss 
 * @param type 
 */
void load_boss(boss_data& boss, boss_type type);

/**
 * @brief the movement for the first boss, chasing the player
 * 
 * @param boss 
 * @param player 
 */
template <typename T>
void chase_player(T& entity, player_data& player);


//-----------------------------------------------BOSS 1--------------------------------------------------//

/**
 * @brief Boss 1 mechanism
 * 
 */
void update_boss_1(boss_data& boss, player_data& player);

/**
 * @brief Update boss 1 phases
 * 
 * @param boss 
 */
void update_boss_1_phase(boss_data& boss);

void update_boss_1_action(boss_data& boss, player_data& player);



/**
 * @brief Initialise the attack range (triangle) of second skill
 * 
 * @param boss 
 * @param player 
 */
void second_skill_triangle(boss_data& boss, const player_data& player);

void boss_1_skill_1(boss_data& boss, player_data& player);

void boss_1_skill_2(boss_data& boss, player_data& player);

void boss_1_skill_3(boss_data& boss, player_data& player);

//-----------------------------------------------BOSS 1 END--------------------------------------------------//




//-----------------------------------------------BOSS 2--------------------------------------------------//

/**
 * @brief Update the phase and actions of boss 2
 * 
 * @param boss 
 * @param player 
 */
void update_boss_2(boss_data& boss, player_data& player);

/**
 * @brief Update boss 2 phases
 * 
 * @param boss 
 */
void update_boss_2_phase(boss_data& boss);

void update_boss_2_action(boss_data& boss, player_data& player);

/**
 * @brief Update boss 2 phases
 * 
 * @param boss 
 */
void update_boss_2_phase(boss_data& boss);

void boss_2_skill_1(boss_data& boss, player_data& player);

void boss_2_skill_2(boss_data& boss, player_data& player);

void boss_2_skill_3(boss_data& boss, player_data& player);

/**
 * @brief update the minions' status based on its type
 * 
 * @param boss 
 * @param player 
 */
void update_minions(boss_data& boss, player_data& player);

//-----------------------------------------------BOSS 2 END--------------------------------------------------//


//-----------------------------------------------BOSS 3--------------------------------------------------//

/**
 * @brief Update the phase and actions of boss 3
 * 
 * @param boss 
 * @param player 
 */
void update_boss_3(boss_data& boss, player_data& player);

/**
 * @brief Update boss 3 phases
 * 
 * @param boss 
 */
void update_boss_3_phase(boss_data& boss);

/**
 * @brief Update boss 3 actions, for attacks and stuns 
 * 
 * @param boss 
 * @param player 
 */
void update_boss_3_action(boss_data& boss, player_data& player);

void boss_3_skill_1(boss_data& boss, player_data& player);

void boss_3_skill_2(boss_data& boss, player_data& player);

void boss_3_skill_3(boss_data& boss, player_data& player);

//-----------------------------------------------BOSS 3 END--------------------------------------------------//

//-----------------------------------------------FINAL BOSS--------------------------------------------------//
/**
 * @brief Update the phase and actions of final boss
 * 
 * @param boss 
 * @param player 
 */
void update_final_boss(boss_data& boss, player_data& player);

/**
 * @brief Update boss 3 phases
 * 
 * @param boss 
 */
void update_final_boss_phase(boss_data& boss);

/**
 * @brief Update final actions, for attacks and stuns 
 * 
 * @param boss 
 * @param player 
 */
void update_final_boss_action(boss_data& boss, player_data& player);



#endif