#ifndef GAME_MECHANISM_H
#define GAME_MECHANISM_H

#include "splashkit.h"
#include "bullet_type.h"
#include "../entities/enemies/enemy_mechanism.h"
#include "../entities/player/player.h"
#include "../utils/dynamic_array.hpp"
#include "../core/game_constants.h"

/**
 * @brief Calculates and return an angle between -2π < x < 2π
 * 
 * @param source 
 * @param destination 
 * @return double 
 */
double calculate_directional_angle(point_2d source, point_2d destination);

/**
 * @brief gets raw angle
 * 
 * @param source 
 * @param destination 
 * @return double 
 */
double calculate_angle(point_2d source, point_2d destination);

/**
 * @brief Calculates the direction, dx and dy based on the base_speed of the entity
 * 
 * @tparam 
 * @tparam 
 * @param source T the entity that spawns the bullet (player or boss or bullet (mage))
 * @param destination the destination that it is pointing towards 
 * @param to_change the bullet to modify  (bullet or enemy)
 */
template <typename T, typename U>
void calculate_direction_between_two_points(T& source, point_2d destination, U& to_change)
{
    double angle = calculate_directional_angle(source.shape.center, destination);

    to_change.horizontal_speed = to_change.base_speed * cos(angle);
    to_change.vertical_speed = -1 * to_change.base_speed * sin(angle);
        if(typeid(U) == typeid(bullet_data) && (typeid(T) == typeid(player_data) || typeid(T) == typeid(boss_data))) //if it is a bullet and it is referencing from a boss or a player
        {
            to_change.shape.center.x = source.shape.center.x + ((source.shape.radius + BULLET_DISTANCE_FROM_ENTITY) * cos(angle));
            to_change.shape.center.y = source.shape.center.y - ((source.shape.radius + BULLET_DISTANCE_FROM_ENTITY) * sin(angle)); 
        }
    
}

/**
 * @brief Checks whether the bullet touches the edge of the screen
 * 
 * @param bullet 
 * @return true 
 * @return false 
 */
bool check_bullet_boundary(bullet_data& bullet);

/**
 * @brief update the bullet's position each second
 * 
 * @param bullet_list 
 */
void update_bullets(dynamic_array<bullet_data>* bullet_list);

/**
 * @brief check collision between one entity and a list of bullet
 * 
 * @tparam T 
 * @param target 
 * @param bullet_list 
 */
template <typename T>
void check_collision(T& target, dynamic_array<bullet_data>* bullet_list)
{
    for(int i = 0; i < bullet_list->size; i++)
    {
        if(circles_intersect(target.shape, bullet_list->data[i].shape) && target.hp > 0)
        {
            if(typeid(T) == typeid(boss_data))
            {
                play_sound_effect("Boss Hit");
            }
            else if(typeid(T) == typeid(player_data))
            {
                play_sound_effect("Player Hit");
            }
            target.hp -= bullet_list->data[i].damage;

            if(target.hp < 0)
            {
                target.hp = 0;
            }
            delete_dynamic_array(bullet_list, i);
            i--;
        }
    }
}

/**
 * @brief Check whether boss overlaps with player. If yes, push each other away
 * 
 * @param boss 
 * @param player 
 */
template < typename T, typename U>
void prevent_overlap(T& mover, U& obstacle)
{
    if(circles_intersect(mover.shape, obstacle.shape))
    {
        double dx = obstacle.shape.center.x - mover.shape.center.x;
        double dy = obstacle.shape.center.y - mover.shape.center.y;
        double direct_distance = sqrt(dx * dx + dy * dy);

        double total_radius = mover.shape.radius + obstacle.shape.radius;
        double overlap = total_radius - direct_distance;

    if(direct_distance == 0)
    {
        dx = 1;
        direct_distance = 1;
    }

        //using congruency
        mover.shape.center.x -= (dx/direct_distance) * overlap;
        mover.shape.center.y -= (dy/direct_distance) * overlap;
    }
}
#endif