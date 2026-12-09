#include "game_gui.h"
#include "../core/game_constants.h"
#include "../entities/npc/npc.h"

/**
 * @brief Draw elements on the screen
 * 
 * @param game 
 */
void draw_UI(const game_data& game)
{
    //draw player and enemy HP
    fill_rectangle(color_gray(), 20, SCREEN_HEIGHT - 100, 200, 20);
    fill_rectangle(color_green(), 20, SCREEN_HEIGHT - 100, 200 * (double)game.player.hp / game.player.max_hp, 20);
    draw_rectangle(color_black(), 50, 10, SCREEN_WIDTH - 300, 50);
    fill_rectangle(color_gray(), 50, 10, SCREEN_WIDTH - 300, 50);
    fill_rectangle(color_red(), 50, 10, (game.boss.hp / game.boss.max_hp) * (SCREEN_WIDTH - 300), 50);
    draw_text("BOSS HP: " + to_string((int)game.boss.hp), color_black(), 30, 150);
    if(game.boss.type == THIRD_BOSS || (game.boss.type == FINAL_BOSS && game.boss.colour == color_yellow()))
    {
        draw_rectangle(color_black(), 50, 100, SCREEN_WIDTH - 300, 25);
        fill_rectangle(color_gray(), 50, 100, SCREEN_WIDTH - 300, 25);
        fill_rectangle(color_cyan(), 50, 100, ((double)game.boss.attack_count / game.boss.max_attack_count) * (SCREEN_WIDTH - 300), 25);
    }

    //draw class
    string class_name;
    switch(game.player.player_class)
    {
        case KNIGHT:
            class_name = "Knight";
            break;
        case ARCHER:
            class_name = "Archer";
            break;
        case MAGE:
            class_name = "Mage";
            break;
    }
    draw_text("Class: " + class_name, color_black(), 20, SCREEN_HEIGHT - 200);
    if(game.can_switch_class)
    {
        draw_text("Press 'L' to switch class", color_black(), 20, SCREEN_HEIGHT - 150);
    }

    //Draw skill
    double skill_ratio = (1 - ((double)game.player.skill_timer / game.player.skill_max_cooldown));
    draw_rectangle(color_black(), SCREEN_WIDTH - 120, SCREEN_HEIGHT - 100, 100, 20);
    if(skill_ratio < 1)
    {
        fill_rectangle(game.player.colour, SCREEN_WIDTH - 120, SCREEN_HEIGHT - 100 + (20 - 20 * skill_ratio), 100,  20 * skill_ratio);
    }
    else
    {
        fill_rectangle(color_gold(), SCREEN_WIDTH - 120, SCREEN_HEIGHT - 100 + (20 - 20 * skill_ratio), 100,  20 * skill_ratio);
    }
    draw_text("SKILL", color_red(), SCREEN_WIDTH - 120 + 10, SCREEN_HEIGHT - 70);

}

/**
 * @brief Draws the player character
 * 
 * @param player 
 */
void draw_player(const player_data& player)
{
    fill_circle(player.colour, player.shape);
    circle inner_shape = player.shape;
    inner_shape.radius = player.shape.radius * 0.55;
    fill_circle(color_white(), inner_shape);

    draw_circle(color_black(), player.shape);
    draw_circle(color_black(), inner_shape);
}

/**
 * @brief Draw enemy
 * 
 * @param boss 
 */
void draw_enemy(const boss_data& boss)
{
    if(boss.hp > 0)
    {
        if(boss.is_attacking && (boss.type == FIRST_BOSS || (boss.type == FINAL_BOSS && boss.colour == color_red())))
        {
            if(boss.attack_pattern == 1 && boss.charge_timer > 0)
            {
                fill_circle(color_gray(), boss.shape.center, boss.shape.radius + boss.attack_range);
            }
            else if(boss.attack_pattern == 2)
            {
                if((boss.charge_timer > boss.charging_duration - 15)) //attacked and charging again;
                {
                    fill_triangle(color_red(), boss.second_skill_range);
                }
                else if(boss.charge_timer > 0) //when charging up
                {
                    fill_triangle(color_gray(), boss.second_skill_range);
                }
                
            }
        }
        else if(!boss.is_attacking && (boss.type == FIRST_BOSS || (boss.type == FINAL_BOSS && boss.colour == color_red())))
        {
            if(boss.stunned_timer > boss.stunned_duration - 15 && boss.previous_attack_pattern == 1)
            {
                fill_circle(boss.colour, boss.shape.center, boss.shape.radius + boss.attack_range);
            }
            else if(boss.stunned_timer >boss.stunned_duration - 15 && boss.previous_attack_pattern == 2) //attacked and charging again;
            {
                fill_triangle(color_red(), boss.second_skill_range);
            }   
            
        }
        
        fill_circle(boss.colour, boss.shape);
        draw_circle(color_black(), boss.shape);

        if((boss.type == THIRD_BOSS || (boss.type == FINAL_BOSS && boss.colour == color_yellow())) && boss.stunned_timer <= 0)
        {
            double start_angle = boss.current_angle - (M_PI / 3);
            double end_angle = boss.current_angle + (M_PI / 3);
            double step = 0.05;

            color shield_color = color_cyan();
            if(boss.attack_count < boss.max_attack_count * 0.3)
            {
                shield_color = color_red();
            }

            //draw shield by drawing multiple lines
            for(double a = start_angle; a < end_angle; a += step)
            {
                double r = boss.shape.radius + 15;

                point_2d p1;
                point_2d p2;

                p1.x = boss.shape.center.x + r * cos(a);
                p1.y = boss.shape.center.y - r * sin(a);

                p2.x = boss.shape.center.x + r * cos(a + step);
                p2.y = boss.shape.center.y - r * sin(a + step);

                draw_line(shield_color, p1, p2);
                draw_line(shield_color, point_at(p1.x + 1, p1.y + 1), point_at(p2.x + 1, p2.y + 1));
            }
        }
        
    }  
}

/**
 * @brief Draw active bullet
 * 
 * @param bullet_list 
 */
void draw_bullets(const dynamic_array<bullet_data>* bullet_list)
{
    for(int i = 0; i < bullet_list->size; i++)
    {
        fill_circle(bullet_list->data[i].colour, bullet_list->data[i].shape);
    }
}

void draw_class_selection(const player_data& player)
{
    clear_screen(color_white());
    string current_class;
    switch(player.player_class)
    {
        case KNIGHT:
            current_class = "Knight";
            break;
        case ARCHER:
            current_class = "Archer";
            break;
        case MAGE:
            current_class = "Mage";
            break;
    }
    draw_text("Current class: " + current_class, color_black(), "Arial", 20, 50, 50);
    draw_text("Press 1 for knight", color_black(), "Arial", 20, 50, 100);
    draw_text("Press 2 for archer", color_black(), "Arial", 20, 50, 150);
    draw_text("Press 3 for mage", color_black(), "Arial", 20, 50, 200);
    draw_text("Press 'L' to return", color_black(), "Arial", 20, 50, 250);
}

void draw_pause()
{
    clear_screen(color_light_blue());
    draw_text("PAUSE", color_black(), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2);
    draw_text("Press R to RETURN LOBBY", color_black(), (SCREEN_WIDTH / 2), (SCREEN_HEIGHT / 2) + 30);
    draw_text("Press K to SAVE GAME", color_black(), (SCREEN_WIDTH / 2), (SCREEN_HEIGHT / 2) + 40);
    draw_text("Press L to LOAD GAME", color_black(), (SCREEN_WIDTH / 2), (SCREEN_HEIGHT / 2) + 50);
}


/**
 * @brief Game Over Screen
 * 
 */
void draw_game_over()
{
    clear_screen(color_red());
    draw_text("YOU DIED", color_white(), "Arial", 70, SCREEN_WIDTH / 2 - 60, SCREEN_HEIGHT / 2 - 50);
    draw_text("Press R to Restart", color_white(), "Arial", 20, SCREEN_WIDTH /2 - 60, SCREEN_HEIGHT / 2 + 20);
}

/**
 * @brief Draw victory screen
 * 
 */
void draw_victory(const game_data& game)
{
    clear_screen(color_white());
    draw_text("VICTORY!", color_gold(), "Arial", 100, SCREEN_WIDTH/2 - 25, SCREEN_HEIGHT/2 - 50);
    string result;
    switch(game.boss.type)
    {
        case FIRST_BOSS:
            result = "Boss 1 Defeated";
            break;
        case SECOND_BOSS:
            result = "Boss 2 Defeated";
            break;
        case THIRD_BOSS:
            result = "Boss 3 Defeated";
            break;
        case FINAL_BOSS:
            result = "Final Boss Defeated";
            break;
    }
    draw_text(result, color_black(), "Arial", 20, SCREEN_WIDTH/2 - 50, SCREEN_HEIGHT/2 + 20);
    draw_text("Press R to Play Again", color_black(), "Arial", 20, SCREEN_WIDTH / 2 - 70, SCREEN_HEIGHT / 2 + 50);
}

/**
 * @brief Draw the lobby for the game
 * 
 */
void draw_lobby(game_data& game)
{
    clear_screen(color_white());

    fill_rectangle(color_red(), 0, (SCREEN_HEIGHT / 2) - 100, 100, 200);
    draw_text("Boss 1", color_white(), 30, (SCREEN_HEIGHT / 2));
    
    fill_rectangle(color_blue(), (SCREEN_WIDTH / 2) - 100, SCREEN_HEIGHT - 100, 200, 100);
    draw_text("Boss 2", color_white(), SCREEN_WIDTH / 2 - 30, SCREEN_HEIGHT - 50);

    fill_rectangle(color_green(), SCREEN_WIDTH - 100, (SCREEN_HEIGHT / 2) - 100, 100, 200);
    draw_text("Boss 3", color_white(), SCREEN_WIDTH - 60, SCREEN_HEIGHT / 2);

    if(game.boss_1_defeated && game.boss_2_defeated && game.boss_3_defeated)
    {
        fill_rectangle(color_purple(), (SCREEN_WIDTH / 2) - 100, 0, 200, 100);
        draw_text("Final Boss", color_white(), (SCREEN_WIDTH / 2) - 40, 40);
    }
    else
    {
        fill_rectangle(color_gray(), (SCREEN_WIDTH / 2) - 100, 0, 200, 100);
    }


    draw_text("Enter a gate to start", color_black(), SCREEN_WIDTH / 2 - 100, SCREEN_HEIGHT / 2);

    for(int i = 0; i < game.npc->size; i++)
    {
        if(game.current_map_x == game.npc->data[i].map_x && game.current_map_y == game.npc->data[i].map_y)
        {
            draw_npc(game.npc->data[i], game.player);
        } 
    }

    draw_player(game.player); 
}

void draw_start()
{
    clear_screen(color_dark_gray());
    draw_text("Bullet CHAOS", color_white(), "Bodoni 72", 100, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2);
    draw_text("Press E to Start", color_white(), "Bodoni 72", 75, (SCREEN_WIDTH / 2) - 20, 50 + SCREEN_HEIGHT / 2);
}

void draw_minions(const minion_data& minion)
{
    fill_circle(minion.colour, minion.shape);
}

/**
 * @brief Draw the npc and its text box
 * 
 * @param npc 
 * @param player 
 */
void draw_npc(npc_data& npc, const player_data& player)
{
    fill_circle(npc.colour, npc.shape);
    if(point_point_distance(player.shape.center, npc.shape.center) < 50 && !npc.is_talking)
    {
        draw_text("Press E to Talk", color_black(), npc.shape.center.x, npc.shape.center.y - 30);
    }
    else if(npc.is_talking)
    {
        fill_rectangle(color_white(), 100, SCREEN_HEIGHT - 100, 500, 80);
        draw_text(npc.dialogues[npc.dialogue_line], color_black(), 120, SCREEN_HEIGHT - 80);
    }
}