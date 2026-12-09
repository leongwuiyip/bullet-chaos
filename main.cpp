#include "splashkit.h"
#include "core/game_data.h"
#include "core/game_loop.h"
#include "core/resources.h"

int main()
{
    //Open game window
    open_window("Game", SCREEN_WIDTH, SCREEN_HEIGHT);

    load_resources();

    //Create new game
    game_data game = new_game();

    while(!quit_requested())
    {
        //read user input
        process_events();

        //update the game logic
        update_game(game);

        //Update game visual
        draw_game(game);
    }

    free_resources(game);

    return 0;
}