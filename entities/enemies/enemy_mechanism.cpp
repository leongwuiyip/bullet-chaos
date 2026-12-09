#include "enemy_mechanism.h"
#include "../../mechanics/game_mechanism.h"


/**
 * @brief Initialise the base data of a boss. Initialise it to the first boss
 * 
 * @return boss_data 
 */
boss_data new_boss()
{
    boss_data boss;
    boss.attack = 30;
    boss.base_speed = 2;
    boss.colour = color_red();
    boss.hp = 3000;
    boss.max_hp = 3000;
    boss.shape.center.x = SCREEN_WIDTH / 2;
    boss.shape.center.y = SCREEN_HEIGHT / 2;
    boss.shape.radius = 60;
    boss.current_phase = 1;

    boss.horizontal_speed = 0;
    boss.vertical_speed = 0;


    boss.boss_bullet = new_dynamic_array<bullet_data>(10);


    //Boss 1
    boss.is_attacking = false;
    boss.charge_timer = 0;
    boss.stunned_timer = 0;
    boss.sprint_multiplier = 2.5;
    boss.type = FIRST_BOSS;
    boss.attack_range = 100;
    boss.attack_pattern = 1; 
    boss.previous_attack_pattern = 1; 
    boss.attack_count = 0;
    boss.max_attack_count = 3;

    //boss 2
    boss.minions = new_dynamic_array<minion_data>(10);
    
    return boss;
}

void update_boss(boss_data& boss, player_data& player)
{
    //update based on boss type
    switch(boss.type)
    {
        case FIRST_BOSS:
            update_boss_1(boss, player);
            break;
        case SECOND_BOSS:
            update_boss_2(boss, player);
            break;
        case THIRD_BOSS:
            update_boss_3(boss, player);
            break;
        case FINAL_BOSS:
            update_final_boss(boss, player);
            break;
    }
}

/**
 * @brief Load a specific boss into the game with all stats reset
 * 
 * @param boss 
 * @param type 
 */
void load_boss(boss_data& boss, boss_type type)
{
    boss.is_attacking = false;
    boss.charge_timer = 0;
    boss.stunned_timer = 120;
    boss.attack_count = 0;
    boss.boss_bullet = new_dynamic_array<bullet_data>(10);
    boss.current_phase = 1;
    switch(type)
    {
        case FIRST_BOSS:
            boss.attack = 15;
            boss.base_speed = 2;
            boss.colour = color_red();
            boss.hp = 1500;
            boss.max_hp = 1500;
            boss.shape.center.x = SCREEN_WIDTH / 2;
            boss.shape.center.y = SCREEN_HEIGHT / 2;
            boss.shape.radius = 60;

            boss.horizontal_speed = 0;
            boss.vertical_speed = 0;


            //Boss 1
            boss.sprint_multiplier = 2.5;
            boss.type = FIRST_BOSS;
            boss.attack_range = 100;
            boss.attack_pattern = 1; 
            boss.previous_attack_pattern = 1; 
            boss.max_attack_count = 3;
            break;
        case SECOND_BOSS:
            boss.type = SECOND_BOSS;
            boss.attack = 12;
            boss.base_speed = 2.0;
            boss.colour = color_dark_blue();
            boss.hp = 2000;
            boss.max_hp = 2000;

            boss.shape.center.x = SCREEN_WIDTH / 2;
            boss.shape.center.y = SCREEN_HEIGHT / 2;
            boss.shape.radius = 60;

            boss.minions = new_dynamic_array<minion_data>(10);

            boss.attack_range = 300;
            boss.attack_pattern = 1;
            boss.previous_attack_pattern = 1;
            boss.max_attack_count = 3;
            boss.stunned_duration = 60;
            boss.charge_timer = 135;
            boss.attack_count = 0;
            boss.charge_timer = 0;
            break;

        case THIRD_BOSS:
            boss.type = THIRD_BOSS;
            boss.attack = 10;
            boss.base_speed = 2;
            boss.colour = color_yellow();
            boss.hp = 1500;
            boss.max_hp = 1500;

            boss.shape.center.x = SCREEN_WIDTH / 2;
            boss.shape.center.y = SCREEN_HEIGHT / 2;
            boss.shape.radius = 60;  

            boss.minions = new_dynamic_array<minion_data>(10);

            boss.attack_range = 200;
            boss.attack_pattern = 1;
            boss.previous_attack_pattern = 1;
            boss.max_attack_count = 400;
            boss.stunned_duration = 600;
            boss.charge_timer = 60;
            boss.attack_count = 400;
            boss.charge_timer = 0;

            break;
        case FINAL_BOSS:
            boss.type = FINAL_BOSS;
            boss.max_hp = 4000;
            boss.hp = 4000;
            boss.attack = 25;
            boss.base_speed = 3;
            boss.colour = color_black();

            boss.shape.center.x = SCREEN_WIDTH / 2;
            boss.shape.center.y = SCREEN_HEIGHT / 2;
            boss.shape.radius = 60;  

            boss.boss_bullet = new_dynamic_array<bullet_data>(10);
            boss.minions = new_dynamic_array<minion_data>(10);
            boss.charge_timer = 0;
            boss.attack_count = 0;

            boss.attack_pattern = 1;
            boss.attack_range = 200;
            boss.charging_duration = 0;
            boss.current_angle = 0;
            boss.horizontal_speed = 0;
            boss.vertical_speed = 0;
            boss.is_attacking = false;
            boss.max_attack_count = 0;
            boss.sprint_multiplier = 3;
            boss.stunned_duration = 0;
            break;
    }
}

/**
 * @brief the movement for the first boss, chasing the player
 * 
 * @param boss 
 * @param player 
 */
template <typename T>
void chase_player(T& entity, player_data& player)
{
    double saved_speed = entity.base_speed;
    
    calculate_direction_between_two_points(entity, player.shape.center, entity);

    entity.shape.center.x += entity.horizontal_speed;
    entity.shape.center.y += entity.vertical_speed;
    entity.base_speed = saved_speed;

    prevent_overlap(entity, player);

    //Edge check
    if(entity.shape.center.x + entity.shape.radius > SCREEN_WIDTH)
    {
        entity.shape.center.x = SCREEN_WIDTH - entity.shape.radius;
    }
    else if(entity.shape.center.x - entity.shape.radius < 0)
    {
        entity.shape.center.x = entity.shape.radius;
    }

    if(entity.shape.center.y + entity.shape.radius > SCREEN_HEIGHT)
    {
        entity.shape.center.y = SCREEN_HEIGHT - entity.shape.radius;
    }
    else if(entity.shape.center.y - entity.shape.radius < 0)
    {
        entity.shape.center.y = entity.shape.radius;
    }
}

//-----------------------------------------------BOSS 1--------------------------------------------------//
void update_boss_1(boss_data& boss, player_data& player)
{
    update_boss_1_phase(boss);
    update_boss_1_action(boss, player);
}

/**
 * @brief Update boss 1 phases
 * 
 * @param boss 
 */
void update_boss_1_phase(boss_data& boss)
{
    double hp_percent = boss.hp / boss.max_hp;
    double stage = 0;

    if(hp_percent > 0.7) //phase 1
    {
        boss.base_speed = 2.0;
        boss.charging_duration = 90;
        boss.stunned_duration = 180;
        stage = 1;
    }
    else if(hp_percent > 0.30) //phase 2
    {
        boss.base_speed = 3.5;
        boss.charging_duration = 60;
        boss.stunned_duration = 120;
        stage = 2;
    }
    else //phase 3
    {
        boss.colour = color_dark_red();
        boss.base_speed = 5.0;
        boss.charging_duration = 40;
        boss.stunned_duration = 80;
        stage = 3;
    }

    if(stage > boss.current_phase)
    {
        play_sound_effect("Boss Phase");
        boss.current_phase = stage;
    }
}

/**
 * @brief Update boss 1 actions, for attacks and stuns 
 * 
 * @param boss 
 * @param player 
 */
void update_boss_1_action(boss_data& boss, player_data& player)
{
    if(boss.is_attacking) //if attacking, change colour
    {
        boss.colour = color_orange();
    }
    else if(boss.hp / boss.max_hp > 0.3) //in phase 3, change colour
    {
        boss.colour = color_red();
    }

    if(boss.stunned_timer > 0)//if the boss is stunned (stunned timer is more than 0)
    {
        boss.colour = color_gray();

        boss.stunned_timer--;
    }
    else    // not stunned anymore
    {
        switch(boss.attack_pattern)
        {
            case 1:
                boss_1_skill_1(boss, player);
                break;
            case 2:
                boss_1_skill_2(boss, player);
                break;
            case 3:
                boss_1_skill_3(boss, player);
                break;
        }
    }
}

/**
 * @brief Initialise the attack range (triangle) of second skill
 * 
 * @param boss 
 * @param player 
 */
void second_skill_triangle(boss_data& boss, const player_data& player)
{
    boss.locked_attack_angle = calculate_directional_angle(boss.shape.center, player.shape.center);
    double point_1_x = boss.shape.center.x + boss.shape.radius * cos(boss.locked_attack_angle);
    double point_1_y = boss.shape.center.y - boss.shape.radius * sin(boss.locked_attack_angle);
    
    double point_2_x = point_1_x + 400 * cos(boss.locked_attack_angle - M_PI / 4);
    double point_2_y = point_1_y - 400 * sin(boss.locked_attack_angle - M_PI / 4);

    double point_3_x = point_1_x + 400 * cos(boss.locked_attack_angle + M_PI / 4);
    double point_3_y = point_1_y - 400 * sin(boss.locked_attack_angle + M_PI / 4);

    boss.second_skill_range = triangle_from(point_1_x, point_1_y, point_2_x, point_2_y, point_3_x, point_3_y);
}

void boss_1_skill_1(boss_data& boss, player_data& player)
{
    double dist = point_point_distance(boss.shape.center, player.shape.center);
    //Attack pattern 1
    if(boss.is_attacking) //charging
    {
        boss.charge_timer--;

        if(boss.charge_timer <= 0) //finish charging
        {
            boss.is_attacking = false;

            // hitbox check
            if(dist < boss.shape.radius + player.shape.radius + boss.attack_range) 
            {
                play_sound_effect("Player Hit");
                player.hp -= boss.attack;
                if(player.hp < 0)
                {
                    player.hp = 0;
                }
            }
            
            boss.stunned_timer = boss.stunned_duration;
            boss.previous_attack_pattern = boss.attack_pattern;
            boss.attack_pattern = rnd(3) + 1;
        }
    }
    else // when chasing
    {
        if(dist < boss.attack_range + boss.shape.radius) //if close enough, charge up
        {
            play_sound_effect("Boss Charge");
            boss.is_attacking = true;
            boss.charge_timer = boss.charging_duration;
        }
        else //if not close enough, chase
        {
            double original_speed = boss.base_speed;

            if (dist > boss.attack_range) //if too far away, run faster
            {
                boss.base_speed = original_speed * boss.sprint_multiplier;
            }

            chase_player(boss, player);

            boss.base_speed = original_speed;
        }
    }
}

void boss_1_skill_2(boss_data& boss, player_data& player)
{
    double dist = point_point_distance(boss.shape.center, player.shape.center);
    //Attack pattern 2
    if(boss.is_attacking) 
    {
        if(boss.charge_timer > 0) //charging
        {
            boss.charge_timer--;
        }
        else if(boss.charge_timer <= 0 && boss.attack_count < boss.max_attack_count) //finish charging and haven't finish attacking
        {
            play_sound_effect("Boss Charge");
            // hitbox check
            if(circle_triangle_intersect(player.shape, boss.second_skill_range)) 
            {
                play_sound_effect("Player Hit");
                player.hp -= boss.attack;
                if(player.hp < 0)
                {
                    player.hp = 0;
                }
            }
            double dash_distance = boss.base_speed * 30;
            boss.shape.center.x += dash_distance * cos(boss.locked_attack_angle);
            boss.shape.center.y -= dash_distance * sin(boss.locked_attack_angle);
            second_skill_triangle(boss, player);
            boss.attack_count++;
            boss.charge_timer = boss.charging_duration;
            
        }
        else if(boss.attack_count >= boss.max_attack_count) //After third attack, stunned
        {
            boss.attack_count = 0;
            boss.is_attacking = false;
            boss.stunned_timer = boss.stunned_duration;
            boss.previous_attack_pattern = boss.attack_pattern;
            boss.attack_pattern = rnd(3) + 1;
        }
    }
    else // when chasing
    {

        if(dist < boss.attack_range + boss.shape.radius + 100) //if close enough, charge up
        {
            second_skill_triangle(boss, player);
            play_sound_effect("Boss Charge");
            boss.is_attacking = true; //starts attacking
            boss.charge_timer = boss.charging_duration; //starts charging
            boss.attack_count = 0;
            
        }
        else //if not close enough, chase
        {
            chase_player(boss, player);
        }
    }
}

void boss_1_skill_3(boss_data& boss, player_data& player)
{   
    boss.is_attacking = true;
    if(boss.charge_timer > 0) //charging
    {
        boss.charge_timer--;
    }
    else if(boss.charge_timer <= 0 && boss.attack_count < boss.max_attack_count) //finish charging and haven't finish attacking
    {
        play_sound_effect("Boss Charge");
        int bullet_total = 16;
        double step = 2 * M_PI / bullet_total;
        double offset = (boss.attack_count % 2) * step / 2;

        for(int i = 0; i < 16; i++)
        {
            bullet_data result;
            result.base_speed = 8;
            result.colour = color_blanched_almond();
            result.damage = boss.attack;
            result.is_active = true;
            result.shape.radius = 10;
            result.tracking_timer = 0;

            double angle = (i * step) + offset;
            result.horizontal_speed = result.base_speed * cos(angle);
            result.vertical_speed = - result.base_speed * sin(angle);
            result.shape.center.x = boss.shape.center.x + (boss.shape.radius * cos(angle));
            result.shape.center.y = boss.shape.center.y - (boss.shape.radius * sin(angle));

            add_dynamic_array(boss.boss_bullet, result);
        }

        boss.attack_count++;
        boss.charge_timer = boss.charging_duration;
        
    }
    else if(boss.attack_count >= boss.max_attack_count) //After third attack, stunned
    {
        boss.attack_count = 0;
        boss.is_attacking = false;
        boss.stunned_timer = boss.stunned_duration;
        boss.previous_attack_pattern = boss.attack_pattern;
        boss.attack_pattern = rnd(3) + 1;
    }
}

//-----------------------------------------------BOSS 1 END--------------------------------------------------//


//-----------------------------------------------BOSS 2--------------------------------------------------//

/**
 * @brief Update the phase and actions of boss 2
 * 
 * @param boss 
 * @param player 
 */
void update_boss_2(boss_data& boss, player_data& player)
{
    update_boss_2_phase(boss);
    update_boss_2_action(boss, player);
    update_minions(boss, player);
}

/**
 * @brief Update boss 2 phases
 * 
 * @param boss 
 */
void update_boss_2_phase(boss_data& boss)
{
    double hp_percent = boss.hp / boss.max_hp;
    int stage = 0;

    if(hp_percent > 0.7) //phase 1
    {
        boss.charging_duration = 20;
        boss.stunned_duration = 120;
        stage = 1;
    }
    else if(hp_percent > 0.30) //phase 2
    {
        boss.charging_duration = 10;
        boss.stunned_duration = 90;
        stage = 2;
    }
    else //phase 3
    {
        if(boss.type == SECOND_BOSS)
        {
            boss.colour = color_dark_blue();
        }
        boss.charging_duration = 5;
        boss.stunned_duration = 45;
        stage = 3;
    }
    if(stage > boss.current_phase)
    {
        play_sound_effect("Boss Phase");
        boss.current_phase = stage;
    }
}

/**
 * @brief Update boss 2 actions, for attacks and stuns 
 * 
 * @param boss 
 * @param player 
 */
void update_boss_2_action(boss_data& boss, player_data& player)
{
    if(boss.is_attacking) //if attacking, change colour
    {
        boss.colour = color_orange();
    }
    else if(boss.hp / boss.max_hp > 0.3) //in phase 3, change colour
    {
        boss.colour = color_red();
    }

    if(boss.stunned_timer > 0)//if the boss is stunned (stunned timer is more than 0)
    {
        boss.colour = color_gray();
        boss.stunned_timer--;
    }
    else    // not stunned anymore
    {
        switch(boss.attack_pattern)
        {
            case 1:
                boss_2_skill_1(boss, player);
                break;
            case 2:
                boss_2_skill_2(boss, player);
                break;
            case 3:
                boss_2_skill_3(boss, player);
                break;
        }
    }
}

void boss_2_skill_1(boss_data& boss, player_data& player)
{
    const int MAX_LIMIT = 6;
    if(boss.minions->size < MAX_LIMIT)
    {
        minion_data result;
        result.type = (minion_type)(rnd(3));
        result.minion_bullets = new_dynamic_array<bullet_data>(10);
        switch(result.type)
        {
            case SPIRAL:
                result.attack_interval = 13;
                result.attack_timer = result.attack_interval;
                result.base_speed = 0;
                result.bullet_angle_step = M_PI / 18;
                result.colour = color_purple();
                result.hp = 40;
                result.shape.radius = 25;
                break;
            case CHASER:
                result.attack_interval = 45;
                result.attack_timer = result.attack_interval;
                result.base_speed = 2.5;
                result.colour = color_cyan();
                result.hp = 30;
                result.shape.radius = 15;
                break;
            case SHOOTER:
                result.attack_interval = 105;
                result.attack_timer = result.attack_interval;
                result.base_speed = 3.5;
                result.colour = color_orange();
                result.hp = 20;
                result.shape.radius = 20;
        }

        double angle = rnd() * 2 * M_PI;
        result.shape.center.x = boss.shape.center.x + (boss.shape.radius + 50) * cos(angle);
        result.shape.center.y = boss.shape.center.y + (boss.shape.radius + 50) * sin(angle);
        add_dynamic_array(boss.minions, result);
    }
    
    if(boss.type == SECOND_BOSS)
    {
        boss.previous_attack_pattern = boss.attack_pattern;
        boss.attack_pattern = rnd(3) + 1;
        boss.is_attacking = false;
    }
    else
    {
        if(!boss.is_attacking)
        {
            boss.is_attacking = true;
            boss.charge_timer = 180;
        }
        
        boss.charge_timer--;

        if(boss.charge_timer <= 0)
        {
            boss.is_attacking = false;
            boss.previous_attack_pattern = boss.attack_pattern;
            boss.attack_pattern = rnd(3) + 1;
        }
    
    }
}


void boss_2_skill_2(boss_data& boss, player_data& player)
{
    double dist = point_point_distance(boss.shape.center, player.shape.center);
    //Attack pattern 2
    if(boss.is_attacking) 
    {
        if(boss.charge_timer > 0) //charging
        {
            boss.charge_timer--;
        }
        else if(boss.charge_timer <= 0 && boss.attack_count < 5) //finish charging and haven't finish attacking
        {
            const double bullets_per_wave = 5;
            play_sound_effect("Boss Charge");
            bullet_data result;
            result.base_speed = 7;
            result.colour = color_indigo();
            result.damage = boss.attack;
            result.is_active = true;
            result.shape.radius = 10;

            double x_difference = boss.shape.center.x - player.shape.center.x;
            double y_difference = boss.shape.center.y - player.shape.center.y;
            
            if(abs(x_difference) > abs(y_difference))
            {
                if(x_difference < 0)
                {
                    result.shape.center.x = SCREEN_WIDTH - 10;
                    result.horizontal_speed = -result.base_speed;
                    result.vertical_speed = 0;
                }
                else
                {
                    result.shape.center.x = 20;
                    result.horizontal_speed = result.base_speed;
                    result.vertical_speed = 0;
                }
                double y_step = SCREEN_HEIGHT / (5 * bullets_per_wave);
                for(int i = 0; i < bullets_per_wave; i++)
                {
                    result.shape.center.y = (boss.attack_count * SCREEN_HEIGHT / 5) + i * y_step;
                    add_dynamic_array<bullet_data>(boss.boss_bullet, result);
                }
            }
            else
            {
                if(x_difference < 0)
                {
                    result.shape.center.y = SCREEN_HEIGHT - 20;
                    result.horizontal_speed = 0;
                    result.vertical_speed = -result.base_speed;
                }
                else
                {
                    result.shape.center.y = 20;
                    result.horizontal_speed = 0;
                    result.vertical_speed = result.base_speed;
                }
                double x_step = SCREEN_WIDTH / (5 * bullets_per_wave);
                for(int i = 0; i < bullets_per_wave; i++)
                {
                    result.shape.center.x = (boss.attack_count * SCREEN_WIDTH / 5) + i * x_step;
                    add_dynamic_array<bullet_data>(boss.boss_bullet, result);
                }
            }
            boss.attack_count++;
            boss.charge_timer = 40;
            
        }
        else if(boss.attack_count >= 5) //After 5 waves, stunned
        {
            boss.attack_count = 0;
            boss.is_attacking = false;
            boss.stunned_timer = boss.stunned_duration;
            boss.previous_attack_pattern = boss.attack_pattern;
            boss.attack_pattern = rnd(3) + 1;
        }
    }
    else // when chasing
    {

        if(dist < 400) //if close enough, charge up
        {
            boss.is_attacking = true;
            boss.attack_count = 0;
            boss.charge_timer = 0;
            
        }
        else //if not close enough, chase
        {
            chase_player(boss, player);
        }
    }
}

void boss_2_skill_3(boss_data& boss, player_data& player)
{   
    if(!boss.is_attacking)
    {
        if(boss.minions != nullptr && boss.minions->size > 0 && boss.hp < boss.max_hp * 0.75)
        {
            play_sound_effect("Boss Charge");
            boss.is_attacking = true;
            boss.charge_timer = 120;
            boss.attack_count = 0;
            if(boss.type == SECOND_BOSS)
            {
                boss.colour = color_green();
            }   
            for(int i = 0; i < boss.minions->size; i++)
            {
                boss.minions->data[i].colour = color_pink();
            }   
        }
        else
        {
            boss.attack_pattern = rnd(3) + 1;
        }
    }
    else
    {
        if(boss.charge_timer > 0) //charging
        {
            boss.charge_timer--;
            if(boss.type == SECOND_BOSS)
            {
                boss.colour = color_green();
            }
            if(boss.charge_timer % 2 == 0)
            {
                bullet_data result;
                result.shape.center.x = boss.shape.center.x + rnd(120) - 60;
                result.shape.center.y = boss.shape.center.y + rnd(120) - 60;
                
                double angle = rnd() * 2 * M_PI;

                result.base_speed = 3;
                result.horizontal_speed = result.base_speed * cos(angle);
                result.vertical_speed = - result.base_speed * sin(angle);

                result.colour = color_dark_green();
                result.shape.radius = 15;
                result.damage = boss.attack;
                result.is_active = true;
                add_dynamic_array(boss.boss_bullet, result);
            }
        }
        else if(boss.charge_timer <= 0 && boss.attack_count < 1) //finish charging 
            {
                bool can_heal = boss.minions != nullptr && boss.minions->size > 0 || boss.type == FINAL_BOSS;
                if(can_heal)
                {
                    if(boss.minions != nullptr && boss.minions->size > 0)
                    {
                        boss.hp += 50 * boss.minions->size;
                        
                        while(boss.minions->size > 0)
                        {
                            if(boss.minions -> data[0].minion_bullets != nullptr)
                            {
                                free_dynamic_array(boss.minions->data[0].minion_bullets);
                            }
                            delete_dynamic_array<minion_data>(boss.minions, 0);
                        }
                    }
                    else if(boss.type == FINAL_BOSS)
                    {
                        boss.hp += 200;
                    }
                    if(boss.hp > boss.max_hp)
                    {
                        boss.hp = boss.max_hp;
                    }
                    
                    boss.attack_count++;
                }

                int bullet_total = 16;
                double step = 2 * M_PI / bullet_total;
                for(int i = 0; i < bullet_total; i++)
                {
                    bullet_data result;
                    result.base_speed = 8;
                    result.colour = color_red();
                    result.damage = boss.attack;
                    result.is_active = true;
                    result.shape.radius = 10;
                    result.tracking_timer = 0;

                    double angle = i * step;
                    result.horizontal_speed = result.base_speed * cos(angle);
                    result.vertical_speed = result.base_speed * sin(angle);
                    result.shape.center.x = boss.shape.center.x + (boss.shape.radius * cos(angle));
                    result.shape.center.y = boss.shape.center.y - (boss.shape.radius * sin(angle));
                    add_dynamic_array(boss.boss_bullet, result);
                }   
                boss.attack_count++;
            }
            else //finish phase
            {
            boss.attack_count = 0;
            boss.is_attacking = false;
            boss.stunned_timer = boss.stunned_duration;
            boss.previous_attack_pattern = boss.attack_pattern;
            if(boss.type == SECOND_BOSS)
            {
                boss.colour = color_dark_blue();
            }
            boss.attack_pattern = rnd(3) + 1;
        }       
    }
        
}
    
        


/**
 * @brief update the minions' status based on its type
 * 
 * @param boss 
 * @param player 
 */
void update_minions(boss_data& boss, player_data& player)
{
    if(boss.minions->size > 0)
    {
        for(int i = 0; i < boss.minions->size; i++)
        {
            switch(boss.minions->data[i].type)
            {
                case SPIRAL:
                    if(boss.minions->data[i].attack_timer >= boss.minions->data[i].attack_interval)
                    {
                        bullet_data temp_bullet;
                        temp_bullet.base_speed = 3;
                        temp_bullet.colour = color_magenta();
                        temp_bullet.damage = boss.attack * 0.2;
                        temp_bullet.is_active = true;
                        temp_bullet.tracking_timer = 0;
                        temp_bullet.shape.radius = 5;
                        temp_bullet.shape.center.x = boss.minions->data[i].shape.center.x + sin(boss.minions->data[i].current_angle) * boss.minions->data[i].shape.radius;
                        temp_bullet.shape.center.y = boss.minions->data[i].shape.center.y - cos(boss.minions->data[i].current_angle) * boss.minions->data[i].shape.radius;
                        temp_bullet.horizontal_speed = temp_bullet.base_speed * sin(boss.minions->data[i].current_angle);
                        temp_bullet.vertical_speed = - temp_bullet.base_speed * cos(boss.minions->data[i].current_angle);
                        boss.minions->data[i].current_angle += boss.minions->data[i].bullet_angle_step;
                        boss.minions->data[i].attack_timer = 0;
                        add_dynamic_array(boss.minions->data[i].minion_bullets, temp_bullet);
                    }
                    else
                    {
                        boss.minions->data[i].attack_timer++;
                    }
                    break;
                case CHASER:
                    boss.minions->data[i].attack_timer++;
                    if(point_point_distance(boss.minions->data[i].shape.center, player.shape.center) > player.shape.radius + boss.minions->data[i].shape.radius + 3)
                    {
                        chase_player(boss.minions->data[i], player);
                    }
                    else
                    {
                        if(boss.minions->data[i].attack_timer >= boss.minions->data[i].attack_interval)
                        {
                            const double spread = 11.25 * M_PI / 180;
                            double original_angle = calculate_directional_angle(boss.minions->data[i].shape.center, player.shape.center);
                            for(int j = 0; j < 5; j++)
                            {

                                bullet_data result;
                                result.is_active = true;
                                result.colour = color_green();
                                result.damage = boss.attack * 0.33;
                                result.base_speed = 0;
                                result.horizontal_speed = 0;
                                result.vertical_speed = 0; 
                                result.shape.radius = 10;
                                result.tracking_timer = 5;

                                double new_angle = original_angle - (j * spread);

                                double dist = boss.minions->data[i].shape.radius + 5;
                                result.shape.center.x = boss.minions->data[i].shape.center.x + dist * cos(new_angle);
                                result.shape.center.y = boss.minions->data[i].shape.center.y - dist * sin(new_angle);

                                add_dynamic_array<bullet_data>(boss.minions->data[i].minion_bullets, result);
                            }
                            boss.minions->data[i].attack_timer = 0;
                        }
                    }
                    break;
                case SHOOTER:
                    boss.minions->data[i].attack_timer++;
                    if(point_point_distance(boss.minions->data[i].shape.center, player.shape.center) >= 300 && point_point_distance(boss.minions->data[i].shape.center, player.shape.center) <= 500)
                    {
                        if(boss.minions->data[i].attack_timer >= boss.minions->data[i].attack_interval)
                        {
                            double base_angle = calculate_directional_angle(boss.minions->data[i].shape.center, player.shape.center);
                            for(int j = 0; j < 3; j ++)
                            {

                                bullet_data result;
                                result.is_active = true;

                                result.colour = color_orange();
                                result.damage = boss.attack * 0.5;
                                result.base_speed = 6.5; 
                                result.shape.radius = 9;
                                result.tracking_timer = 0;

                                double dist = boss.minions->data[i].shape.radius + result.shape.radius + 5;

                                double current_shot_angle = base_angle;

                                if(j == 1)
                                {
                                    current_shot_angle += M_PI / 18;
                                }
                                else if(j == 2)
                                {
                                    current_shot_angle -= M_PI / 18;
                                }

                                result.shape.center.x = boss.minions->data[i].shape.center.x + dist * cos(current_shot_angle);
                                result.shape.center.y = boss.minions->data[i].shape.center.y - dist * sin(current_shot_angle);
                                result.horizontal_speed = result.base_speed * cos(current_shot_angle);
                                result.vertical_speed = - result.base_speed * sin(current_shot_angle);
                                add_dynamic_array<bullet_data>(boss.minions->data[i].minion_bullets, result);
                            }
                            boss.minions->data[i].attack_timer = 0;
                        }
                    }
                    else if (point_point_distance(boss.minions->data[i].shape.center , player.shape.center) > 500)
                    {
                        chase_player(boss.minions->data[i], player);
                    }
                    else
                    {
                        double retreat_angle = calculate_directional_angle(boss.minions->data[i].shape.center, player.shape.center) - M_PI;
                        double to_retreat_x = boss.minions->data[i].base_speed * cos(retreat_angle);
                        double to_retreat_y = - boss.minions->data[i].base_speed * sin(retreat_angle);

                        double predicted_x = boss.minions->data[i].shape.center.x + to_retreat_x;
                        double predicted_y = boss.minions->data[i].shape.center.y + to_retreat_y;

                        if(predicted_x < 50 || predicted_x > SCREEN_WIDTH - 50 || predicted_y < 50 || predicted_y > SCREEN_HEIGHT - 50)
                        {
                            double temp = to_retreat_x;
                            to_retreat_x = -to_retreat_y;
                            to_retreat_y = temp;
                        }

                        boss.minions->data[i].horizontal_speed = to_retreat_x;
                        boss.minions->data[i].vertical_speed = to_retreat_y;
                        boss.minions->data[i].shape.center.x += boss.minions->data[i].horizontal_speed;
                        boss.minions->data[i].shape.center.y += boss.minions->data[i].vertical_speed;
                    }
                    break;
                
            }
        }
    }
    
}
//-----------------------------------------------BOSS 2 END--------------------------------------------------//

//-----------------------------------------------BOSS 3--------------------------------------------------//

/**
* IMPORTANT NOTE
* in boss 3, max_attack_count is used as MAX_SHIELD_HP
* attack_account  is used as SHIELD HP
*/


/**
 * @brief Update the phase and actions of boss 3
 * 
 * @param boss 
 * @param player 
 */
void update_boss_3(boss_data& boss, player_data& player)
{
    update_boss_3_phase(boss);
    update_boss_3_action(boss, player);
}

/**
 * @brief Update boss 3 phases
 * 
 * @param boss 
 */
void update_boss_3_phase(boss_data& boss)
{
    double hp_percent = boss.hp / boss.max_hp;
    int stage = 0;

    if(hp_percent > 0.7) //phase 1
    {
        boss.charging_duration = 60;
        boss.stunned_duration = 300;
        stage = 1;
    }
    else if(hp_percent > 0.30) //phase 2
    {
        boss.charging_duration = 45;
        boss.stunned_duration = 300;
        stage = 2;
    }
    else //phase 3
    {
        boss.charging_duration = 30;
        boss.stunned_duration = 300;
        stage = 3;
    }

    if(stage > boss.current_phase)
    {
        play_sound_effect("Boss Phase");
        boss.current_phase = stage;
    }
}

/**
 * @brief Update boss 3 actions, for attacks and stuns 
 * 
 * @param boss 
 * @param player 
 */
void update_boss_3_action(boss_data& boss, player_data& player)
{
    boss.current_angle = calculate_directional_angle(boss.shape.center, player.shape.center);
    if(boss.is_attacking) //if attacking, change colour
    {
        boss.colour = color_orange();
    }
    else if(boss.hp / boss.max_hp > 0.3) //in phase 3, change colour
    {
        boss.colour = color_dark_goldenrod();
    }

    if(boss.stunned_timer > 0)//if the boss is stunned (stunned timer is more than 0)
    {
        boss.colour = color_gray();
        free_dynamic_array(boss.boss_bullet);
        boss.boss_bullet = new_dynamic_array<bullet_data>(10);
        boss.attack_count = 0;
        boss.stunned_timer--;

        if(boss.minions->size > 0)
        {
            while(boss.minions->size > 0)
            {
                free_dynamic_array(boss.minions->data[0].minion_bullets);
                delete_dynamic_array(boss.minions, 0);
            }
        }
        
    }
    else    // not stunned anymore
    {
        boss.colour = color_yellow();
        if(boss.attack_count <= 0)
        {
            boss.attack_count = boss.max_attack_count;
        }
        switch(boss.attack_pattern)
        {
            
            case 1:
                boss_3_skill_1(boss, player);
                break;
            case 2:
                boss_3_skill_2(boss, player);
                break;
            case 3:
                boss_3_skill_3(boss, player);
                break;
        }
    }
}

void boss_3_skill_1(boss_data& boss, player_data& player)
{
    if(!boss.is_attacking)
    {
        play_sound_effect("Boss Charge");
        boss.is_attacking = true;
        boss.charge_timer = 400;
        free_dynamic_array<bullet_data>(boss.boss_bullet);
        boss.boss_bullet = new_dynamic_array<bullet_data>(10);
        for(int i = 0; i < 4; i++)
        {
            bullet_data result;
            result.base_speed = 0;
            result.damage = boss.attack;
            result.colour = color_red();
            result.is_active = true;
            result.shape.radius = 25;
            result.horizontal_speed = 0;
            result.vertical_speed = 0;
            result.tracking_timer = 9999;
            result.shape.center = boss.shape.center;

            double base_angle = boss.charge_timer * 0.05;
            double angle = base_angle + (i * M_PI / 2);
            result.shape.center.x = boss.shape.center.x + (boss.shape.radius + 150) * cos(angle);
            result.shape.center.y = boss.shape.center.y - (boss.shape.radius + 150) * sin(angle);
            add_dynamic_array<bullet_data>(boss.boss_bullet, result);
        }
    }
    else
    {
        boss.charge_timer--;
        point_2d previous_center = boss.shape.center;
        chase_player(boss, player);
        double base_angle = boss.charge_timer * 0.05;
        for(int i = 0; i < boss.boss_bullet->size; i++)
        {
            double current_angle = calculate_directional_angle(previous_center, boss.boss_bullet->data[i].shape.center);
            double next_angle = current_angle + 0.05;
            boss.boss_bullet->data[i].shape.center.x = boss.shape.center.x + (boss.shape.radius + 150) * cos(next_angle);
            boss.boss_bullet->data[i].shape.center.y = boss.shape.center.y - (boss.shape.radius + 150) * sin(next_angle);
        }

        if(boss.charge_timer <= 0)
        {
            boss.is_attacking = false;
            free_dynamic_array(boss.boss_bullet);
            boss.boss_bullet = new_dynamic_array<bullet_data>(10);
            boss.previous_attack_pattern = boss.attack_pattern;
            boss.attack_pattern = (int)rnd(3) + 1;
        }
    }
    
}


void boss_3_skill_2(boss_data& boss, player_data& player)
{
    //Attack pattern 2
    if(boss.attack_count < boss.max_attack_count * 0.75 || boss.type == FINAL_BOSS)
    {
        if(!boss.is_attacking || (boss.type == FINAL_BOSS && boss.minions->size == 0)) 
        {
            play_sound_effect("Boss Charge");
            boss.is_attacking = true;
            boss.charge_timer = 300;
            for(int i = 0; i < 5; i++)
            {
                minion_data result;
                result.attack_interval = 0;
                result.attack_timer = 0;
                result.base_speed = 2;
                result.bullet_angle_step = 0;
                result.current_angle = 0;
                result.hp = 5;
                result.minion_bullets = new_dynamic_array<bullet_data>(0);
                result.shape.radius = 15;
                result.colour = color_lime_green();

                double angle_step = M_PI * 2 / 5;
                double starting_angle = i * angle_step;

                result.shape.center.x = boss.shape.center.x + (boss.shape.radius + 300) * cos(starting_angle);
                result.shape.center.y = boss.shape.center.y - (boss.shape.radius + 300) * sin(starting_angle);

                double direction = calculate_directional_angle(result.shape.center, boss.shape.center);

                result.horizontal_speed = result.base_speed * cos(direction);
                result.vertical_speed = - result.base_speed * sin(direction);

                add_dynamic_array(boss.minions, result);
            }
        }
        else
        {
            for(int i = 0; i < boss.minions->size; i ++)
            {
                double direction = calculate_directional_angle(boss.minions->data[i].shape.center, boss.shape.center);
                boss.minions->data[i].horizontal_speed = boss.minions->data[i].base_speed * cos(direction);
                boss.minions->data[i].vertical_speed = - boss.minions->data[i].base_speed * sin(direction);

                boss.minions->data[i].shape.center.x += boss.minions->data[i].horizontal_speed;
                boss.minions->data[i].shape.center.y += boss.minions->data[i].vertical_speed;
                if(circles_intersect(boss.minions->data[i].shape, boss.shape))
                {
                    boss.attack_count += 50;
                    free_dynamic_array(boss.minions->data[i].minion_bullets);
                    delete_dynamic_array<minion_data>(boss.minions, i);
                    i--;
                    if(boss.attack_count > boss.max_attack_count)
                    {
                        boss.attack_count = boss.max_attack_count;
                    }
                }
            }
            boss.charge_timer--;
            if(boss.charge_timer <= 0 || boss.minions->size <= 0)
            {
                boss.is_attacking = false;
                for(int i = 0; i < boss.minions->size; i++)
                {
                    free_dynamic_array(boss.minions->data[i].minion_bullets);
                    delete_dynamic_array<minion_data>(boss.minions, i);
                    i--;
                }
                boss.previous_attack_pattern = boss.attack_pattern;
                boss.attack_pattern = (int)rnd(3) + 1;
            }
        }
    }
    else
    {
        boss.attack_pattern = (int)rnd(3) + 1;
    }    
}

void boss_3_skill_3(boss_data& boss, player_data& player)
{   
    if(!boss.is_attacking)    
    {
        play_sound_effect("Boss Charge");
        boss.is_attacking = true;
        boss.charge_timer = 60;
        if(boss.type == THIRD_BOSS)
        {
            boss.colour = color_orange();
        }
        boss.locked_attack_angle = calculate_directional_angle(boss.shape.center, player.shape.center);
    }
    else
    {
        boss.charge_timer--;
        boss.shape.center.x += 5 * cos(boss.locked_attack_angle);
        boss.shape.center.y -= 5 * sin(boss.locked_attack_angle);
        if(boss.shape.center.x < boss.shape.radius)
        {
            boss.shape.center.x = boss.shape.radius;
        }
        if(boss.shape.center.x > SCREEN_WIDTH - boss.shape.radius)
        {
            boss.shape.center.x = SCREEN_WIDTH - boss.shape.radius;
        }
        if(boss.shape.center.y < boss.shape.radius)
        {
            boss.shape.center.y = boss.shape.radius;
        }
        if(boss.shape.center.y > SCREEN_HEIGHT - boss.shape.radius)
        {
            boss.shape.center.y = SCREEN_HEIGHT - boss.shape.radius;
        }


        if(circles_intersect(boss.shape, player.shape))
        {
            play_sound_effect("Player Hit");
            player.hp -= boss.attack;
            player.shape.center.x += 100 * cos(boss.locked_attack_angle);
            player.shape.center.y -= 100 * sin(boss.locked_attack_angle);
            if(player.shape.center.x < player.shape.radius)
            {
                player.shape.center.x = player.shape.radius;
            }
            if(player.shape.center.x > SCREEN_WIDTH - player.shape.radius)
            {
                player.shape.center.x = SCREEN_WIDTH - player.shape.radius;
            }
            if(player.shape.center.y < player.shape.radius)
            {
                player.shape.center.y = player.shape.radius;
            }
            if(player.shape.center.y > SCREEN_HEIGHT - player.shape.radius)
            {
                player.shape.center.y = SCREEN_HEIGHT - player.shape.radius;
            }
        }
        if(boss.charge_timer <= 0)
        {
            boss.is_attacking = false;
            if(boss.type == THIRD_BOSS)
            {   
                boss.colour = color_yellow();
            }
            boss.attack_pattern = (int)rnd(3) + 1;
        }
    }
}
    
//-----------------------------------------------BOSS 3 END--------------------------------------------------//
    
//-----------------------------------------------FINAL BOSS--------------------------------------------------//

/**
 * @brief Update the phase and actions of final boss
 * 
 * @param boss 
 * @param player 
 */
void update_final_boss(boss_data& boss, player_data& player)
{
    update_final_boss_phase(boss);
    update_final_boss_action(boss, player);
    if(boss.colour != color_yellow())
    {
        update_minions(boss, player);
    }
    
}

/**
 * @brief Update boss 3 phases
 * 
 * @param boss 
 */
void update_final_boss_phase(boss_data& boss)
{
    double hp_percent = boss.hp * 1.0 / boss.max_hp;
    int stage = 0;

    if(hp_percent > 0.7) //phase 1
    {
        boss.sprint_multiplier = 2.2;
        boss.charging_duration = 50;
        boss.stunned_duration = 180;
        stage = 1;
    }
    else if(hp_percent > 0.30) //phase 2
    {
        boss.sprint_multiplier = 2.8;
        boss.charging_duration = 40;
        boss.stunned_duration = 150;
        stage = 2;
    }
    else //phase 3
    {
        boss.sprint_multiplier = 3.5;
        boss.charging_duration = 20;
        boss.stunned_duration = 120;
        stage = 3;
    }

    if(stage > boss.current_phase)
    {
        play_sound_effect("Boss Phase");
        boss.current_phase = stage;
    }
}

/**
 * @brief Update final actions, for attacks and stuns 
 * 
 * @param boss 
 * @param player 
 */
void update_final_boss_action(boss_data& boss, player_data& player)
{
    boss.current_angle = calculate_directional_angle(boss.shape.center, player.shape.center);
    if(boss.stunned_timer > 0) // stunned
    {
        boss.colour = color_black();
        boss.stunned_timer --;
        boss.is_attacking = false;

        //clean memory
        if(boss.boss_bullet->size > 0)
        {
            free_dynamic_array(boss.boss_bullet);
            boss.boss_bullet = new_dynamic_array<bullet_data>(10);
        }

        if(boss.minions != nullptr && boss.minions->size >0)
        {
            while(boss.minions->size > 0)
            {
                if(boss.minions->data[0].minion_bullets != nullptr)
                {
                    free_dynamic_array(boss.minions->data[0].minion_bullets);
                }
                delete_dynamic_array(boss.minions, 0);
            }
        }
    }
    else if(boss.colour != color_black() && boss.previous_attack_pattern != -100)
    {
        boss.colour = color_black();
        boss.charge_timer = 90;
        
        free_dynamic_array(boss.boss_bullet);
        boss.boss_bullet = new_dynamic_array<bullet_data>(10);
    }   
    else if(boss.colour == color_black())
    {
        if(boss.charge_timer > 0) //wait for switching cooldown
        {
                boss.charge_timer--;
        }
        else //can switch alr
        {
            if(boss.minions != nullptr && boss.minions->size > 0)
            {
                while(boss.minions -> size > 0)
                {
                    if(boss.minions->data[0].minion_bullets != nullptr)
                    {
                        free_dynamic_array(boss.minions->data[0].minion_bullets);
                    }
                    delete_dynamic_array(boss.minions , 0);
                }
            }

            
            double max_style;

            if(boss.hp * 1.0 / boss.max_hp > 0.7)
            {
                max_style = 2;
            }
            else
            {
                max_style = 3;
            }

            int choice = (int)rnd(max_style) + 1;
            boss.previous_attack_pattern = -100; //signal that attack is active
            boss.attack_pattern = (int)rnd(3) + 1;
            boss.attack_count = 0;
            boss.max_attack_count = 3;
            boss.is_attacking = false;

            switch(choice)
            {
                case 1:
                    boss.colour = color_red();
                    break;
                case 2:
                    boss.colour = color_blue();
                    if(boss.minions == nullptr)
                    {
                        boss.minions = new_dynamic_array<minion_data>(10);
                    }
                    break;
                case 3:
                    boss.colour = color_yellow();
                    boss.attack_count = 600;
                    boss.max_attack_count = 600;
                    
                    break;
            }
        }
    }
    else  //execution
    {
        if(boss.colour == color_red())
        {
            switch(boss.attack_pattern)
            {
                case 1:
                    boss_1_skill_1(boss, player);
                    break;
                case 2:
                    boss_1_skill_2(boss, player);
                    break;
                case 3:
                    boss_1_skill_3(boss, player);
                    break;
            }
        }
        else if(boss.colour == color_blue())
        {
            switch(boss.attack_pattern)
            {
                case 1:
                    boss_2_skill_1(boss, player);
                    break;
                case 2:
                    boss_2_skill_2(boss, player);
                    break;
                case 3:
                    boss_2_skill_3(boss, player);
                    break;
            }
        }
        else if (boss.colour == color_yellow())
        {
            switch(boss.attack_pattern)
            {
                case 1:
                    boss_3_skill_1(boss, player);
                    break;
                case 2:
                    boss_3_skill_2(boss, player);
                    break;
                case 3:
                    boss_3_skill_3(boss, player);
                    break;
            }
        
        }
  
    }
    
}


//-----------------------------------------------FINAL BOSS END--------------------------------------------------//
