#include "rogue.h"

int main()
{
    Player* player;
    int ch;
    Position* newPosition;

    // game setup
    screenSetup();

    Level* level;
    level = createLevel(0);

    player = playerSetup();

    level->tiles = saveLevelPositions();

    // init player
    mvprintw(player->position.y, player->position.x, "@");
    move(player->position.y, player->position.x);

    /* main game loop */
    while ((ch = getch()) != 'q')
    {
        newPosition = handleInput(ch, player);
        checkPosition(newPosition, player, level->tiles);

    }

    endwin();

    // cleanup
    for (int i = 0; i < ROOM_COUNT; i++)
    {
        if (level->tiles[i] != NULL) free(level->tiles[i]);
    }
    free(level->tiles);
    free(player);

    return 0;
}

/* screen setup*/
int screenSetup()
{
    initscr();
    printw("Hello world!\n");
    noecho();
    refresh();

    return 1;
}



