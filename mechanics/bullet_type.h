#ifndef SHARED_TYPES_H
#define SHARED_TYPES_H

#include "splashkit.h"

/**
 * @brief Includes the data of a bullet
 * 
 */
struct bullet_data
{
    circle shape;
    bool is_active;
    double horizontal_speed;
    double vertical_speed;
    color colour;
    double damage;
    double base_speed;
    int tracking_timer;
};

#endif