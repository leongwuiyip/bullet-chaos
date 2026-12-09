#include <cmath>
#include "game_mechanism.h"
#include "../core/game_constants.h"

/**
 * @brief Checks whether the bullet touches the edge of the screen
 * 
 * @param bullet 
 * @return true 
 * @return false 
 */
bool check_bullet_boundary(bullet_data& bullet)
{
    if(bullet.shape.center.x > SCREEN_WIDTH - bullet.shape.radius || bullet.shape.center.y > SCREEN_HEIGHT - bullet.shape.radius || bullet.shape.center.x < bullet.shape.radius || bullet.shape.center.y < bullet.shape.radius)
    {
        return true;
    }
    else
    {
        return false;
    }
}

/**
 * @brief update the bullet's position each second
 * 
 * @param bullet_list 
 */
void update_bullets(dynamic_array<bullet_data>* bullet_list)
{
    for(int i = 0; i < bullet_list->size; i++)
    {
        if(bullet_list->data[i].is_active)
        {
            bullet_list->data[i].shape.center.x += bullet_list->data[i].horizontal_speed;
            bullet_list->data[i].shape.center.y += bullet_list->data[i].vertical_speed;
        }

        if(bullet_list->data[i].tracking_timer > 0)
        {
            bullet_list->data[i].tracking_timer --;
        }

        if(bullet_list->data[i].base_speed == 0 && bullet_list->data[i].tracking_timer <= 0)
        {
            bullet_list->data[i].is_active = false;
        }

        bool exceed = check_bullet_boundary(bullet_list->data[i]);
        if(exceed || !bullet_list->data[i].is_active)
        {
            delete_dynamic_array(bullet_list, i);
            i--;
        }
    }
}

/**
 * @brief Calculating the angle between two points
 * 
 * @param source 
 * @param destination 
 * @return double 
 */
double calculate_angle(point_2d source, point_2d destination)
{
    double destination_y_for_calculation = SCREEN_HEIGHT - destination.y ;
    double source_y_for_calculation = SCREEN_HEIGHT - source.y;
    double vertical_difference = source_y_for_calculation - destination_y_for_calculation;
    double horizontal_difference = source.x - destination.x;
    double direct_distance = sqrt((vertical_difference * vertical_difference) + (horizontal_difference * horizontal_difference));
    double angle = asin((destination_y_for_calculation - source_y_for_calculation) / direct_distance);
    return angle;
}


double calculate_directional_angle(point_2d source, point_2d destination)
{
    double current_angle = calculate_angle(source, destination);
    if(destination.x < source.x)
    {
        current_angle = M_PI - current_angle;
    }
    return current_angle;
}