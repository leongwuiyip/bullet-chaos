#include "player.h"
#include "../../mechanics/game_mechanism.h" 
#include <cmath>

player_data new_player()
{   
    player_data player;
    player.shape.center.x = SCREEN_WIDTH / 2;
    player.shape.center.y = SCREEN_HEIGHT - 10;
    player.player_speed = 7;
    player.shape.radius = 10;
    player.player_bullet = new_dynamic_array<bullet_data>(20);
    player.player_class = ARCHER;
    player.fire_rate = 15;
    player.fire_rate_cooldown = 0;
    player.attack = 5;
    player.max_hp = 100;
    player.hp = 100;
    player.colour = color_blue();

    //for skills
    player.skill_timer = 0;
    player.skill_active = false;
    player.skill_duration = 0;
    player.skill_max_cooldown = 600;

    return player;
}

/**
 * @brief reads the input and update the state of player
 * 
 * @param player the player to be updated
 */
void handle_character_input(player_data& player, bool can_shoot)
{
    if (key_down(A_KEY) && player.shape.center.x - player.shape.radius - player.player_speed >= 0)
    {
        player.shape.center.x -= player.player_speed;
        
    }
    if (key_down(D_KEY) && player.shape.center.x + player.shape.radius + player.player_speed <= SCREEN_WIDTH)
    {
        player.shape.center.x += player.player_speed;
    }
    if (key_down(W_KEY) && player.shape.center.y - player.shape.radius - player.player_speed >= 0)
    {
        player.shape.center.y -= player.player_speed;
    }
    if (key_down(S_KEY) && player.shape.center.y + player.shape.radius + player.player_speed <= SCREEN_HEIGHT)
    {
        player.shape.center.y += player.player_speed;
    }
    if (key_down(E_KEY) && can_shoot)
    {
        use_skill(player);
    }
    if(mouse_down(LEFT_BUTTON) && can_shoot)
    {
        if(player.fire_rate_cooldown >= player.fire_rate)
        {
            player_shoot_bullet(player);   
        }
    }


}


void update_player(player_data& player, bool can_shoot)
{
    handle_character_input(player, can_shoot);

    if(player.skill_active)
    {
        player.skill_duration--; //skill's duration decreases
        if(player.skill_duration <= 0)
        {
            player.skill_active = false; //skill wear off
        }

        
    }
    if(player.skill_timer > 0)
    {
        player.skill_timer--; //decrease cooldown if it is still in cooldown state
    }
    if(player.fire_rate_cooldown < player.fire_rate)
    {
        player.fire_rate_cooldown++;
    }
}

/**
 * @brief switching class based on key typed
 * HP is scaled using percentage when class is switched
 * 
 * @param player 
 */
void switch_class(player_data& player)
{   
    double hp_percentage = player.hp * 1.0 / player.max_hp;
    if(key_down(NUM_1_KEY))
    {
        player.player_class = KNIGHT;
        player.player_speed = 3;
        player.fire_rate = 30;
        player.attack = 6;   
        player.max_hp = 300;
        player.shape.radius = 15;
        player.colour = color_yellow();
        player.skill_max_cooldown = 900;
    }
    if(key_down(NUM_2_KEY))
    {
        player.player_class = ARCHER;
        player.player_speed = 5.5;
        player.fire_rate = 15;
        player.attack = 6;
        player.max_hp = 100;
        player.shape.radius = 10;
        player.colour = color_blue();
        player.skill_max_cooldown = 600;
    }
    if(key_down(NUM_3_KEY))
    {
        player.player_class = MAGE;
        player.player_speed = 3.2;
        player.fire_rate = 35;
        player.attack = 12;
        player.max_hp = 100;
        player.shape.radius = 10;
        player.colour = color_purple();
        player.skill_max_cooldown = 480;
    }

    player.hp = (int)(player.max_hp * hp_percentage);
    if(player.hp <= 0 && hp_percentage > 0) 
    {
        player.hp = 1;
    }
    player.skill_active = false;

}


bullet_data new_player_bullet(player_data& player)
{
    bullet_data result;
    result.is_active = true;
    result.shape.radius = 8;
    result.tracking_timer = 0;
    
    // Position starts at player center
    result.shape.center = player.shape.center; 

    // Class Specifics
    switch (player.player_class)
    {
        case KNIGHT:
            result.colour = color_yellow();
            result.damage = player.attack;
            result.base_speed = 0; 
            result.shape.radius = 50;
            result.tracking_timer = 10;
            if(player.skill_active)
            {
                result.colour = color_orange();
                result.shape.radius = 70;
            }
            break;
            
        case ARCHER:
            result.colour = color_blue();
            result.damage = player.attack;
            result.base_speed = 8; // Very fast
            break;
            
        case MAGE:
            result.colour = color_purple();
            result.damage = player.attack;
            result.base_speed = 5; // Slow but homing
            result.tracking_timer = 250;
            break;
    }
    
    // Set Initial Velocity towards Mouse
    // (This acts as the default if we don't manually override it like in Knight's logic)
    calculate_direction_between_two_points(player, mouse_position(), result);
    
    return result;
}

/**
 * @brief when a player shoots a bullet, different class have different bullet types
 * 
 * @param player 
 */
void player_shoot_bullet(player_data& player)
{
    play_sound_effect("Player Shoot");
    if(player.player_class == ARCHER || player.player_class == MAGE)
    {
        add_dynamic_array<bullet_data>(player.player_bullet, new_player_bullet(player));
    }
    else if(player.player_class == KNIGHT)
    {
        const double spread = 11.25 * M_PI / 180;
        double original_angle = calculate_directional_angle(player.shape.center, mouse_position());
        for(int i = 0; i < 5; i++)
        {
            bullet_data temp_bullet = new_player_bullet(player);

            double new_angle = original_angle - (i * spread);

            double dist = player.shape.radius + temp_bullet.shape.radius + 5;
            temp_bullet.shape.center.x = player.shape.center.x + dist * cos(new_angle);
            temp_bullet.shape.center.y = player.shape.center.y - dist * sin(new_angle);

            add_dynamic_array<bullet_data>(player.player_bullet, temp_bullet);
            
        }
    }  
    player.fire_rate_cooldown = 0;
}

/**
 * @brief let mage bullet tracks the boss location using the concept of vector blending
 * 
 * @param bullet_list 
 * @param boss 
 */
void update_mage_bullets(dynamic_array<bullet_data>* bullet_list, boss_data boss)
{
    for(int i = 0; i < bullet_list->size; i++)
    {
        const double MAX_CHANGE = 0.08;
        if(bullet_list->data[i].colour == color_purple() && bullet_list->data[i].tracking_timer > 0)
        {
            bullet_data ideal_bullet = bullet_list->data[i];

            //Currently, the bullet travels in that direction
            double current_dx = bullet_list->data[i].horizontal_speed;
            double current_dy = bullet_list->data[i].vertical_speed;

            //assume target is boss
            point_2d target_position = boss.shape.center;
            double boss_distance = point_point_distance(bullet_list->data[i].shape.center, boss.shape.center);

            //check if a minionis nearer
            if((boss.type == SECOND_BOSS || boss.type == THIRD_BOSS) && boss.minions != nullptr)
            {
                for(int j = 0; j < boss.minions-> size; j++)
                {
                    double minion_distance = point_point_distance(bullet_list->data[i].shape.center, boss.minions->data[j].shape.center);
                    double current_target_distance = point_point_distance(bullet_list->data[i].shape.center, target_position);
                    if(minion_distance < current_target_distance)
                    {
                        target_position = boss.minions->data[j].shape.center;
                    }
                }
            }
            

            //Ideal bullet act as an artificial bullet that points straight to boss
            calculate_direction_between_two_points(bullet_list->data[i], target_position, ideal_bullet);

            //To hit the boss, the bullet should travel in that direction
            double ideal_dx = ideal_bullet.horizontal_speed;
            double ideal_dy = ideal_bullet.vertical_speed;

            //the new dx and dy consist of 95% of original dx and dy, and 5% of direct dx and dy.
            //This uses the concept of vectors
            double new_dx = (current_dx * (1 - MAX_CHANGE) + ideal_dx * MAX_CHANGE);
            double new_dy = (current_dy * (1 - MAX_CHANGE) + ideal_dy * MAX_CHANGE);

            //Calculate the hypothenuse (the direct length when x and y changed)
            double length = sqrt(new_dx * new_dx + new_dy * new_dy);

            //using proportion
            if(length != 0)
            {
                bullet_list->data[i].horizontal_speed = (new_dx / length) * bullet_list->data[i].base_speed;
                bullet_list->data[i].vertical_speed = (new_dy / length) * bullet_list->data[i].base_speed;
            }
    
        }
    }
}


void use_skill(player_data& player)
{
    if(player.skill_timer <= 0)
    {
        play_sound_effect("Player Skill");
        //Reset cooldowns
        player.skill_timer  = player.skill_max_cooldown; 

        switch(player.player_class)
        {
            case KNIGHT:
                player.skill_active = true;
                player.skill_duration = 300;
                break;
            case ARCHER:
                bullet_data mine;
                mine.is_active = true;
                mine.base_speed = 0;
                mine.colour = color_dark_green();
                mine.damage = player.attack * 5;
                mine.horizontal_speed = 0;
                mine.shape.center = player.shape.center;
                mine.shape.radius = 15;
                mine.tracking_timer = 300;
                add_dynamic_array(player.player_bullet, mine);
                break;
            case MAGE:
                double base_angle = calculate_directional_angle(player.shape.center, mouse_position());

                double total_arc = M_PI;
                double step_angle = total_arc / 7;
                double start_angle = base_angle  - (total_arc / 2);

                for(int i = 0; i < 8; i++)
                {
                    bullet_data skill_bullet = new_player_bullet(player);

                    double angle = start_angle + (i * step_angle);
                    
                    //don't stack
                    skill_bullet.shape.center.x += 20* cos(angle);
                    skill_bullet.shape.center.y -= 20 * sin(angle);

                    skill_bullet.horizontal_speed = skill_bullet.base_speed * cos(angle);
                    skill_bullet.vertical_speed = - skill_bullet.base_speed * sin(angle);

                    add_dynamic_array(player.player_bullet, skill_bullet);
                }
        }

    }
}