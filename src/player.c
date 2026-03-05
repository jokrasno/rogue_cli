#include "rogue.h"

/* player setup */
Player* playerSetup()
{
    Player* newPlayer;
    newPlayer = (Player *)malloc(sizeof(Player));

    newPlayer->position.x = 14;
    newPlayer->position.y = 14;
    newPlayer->health = 10;

    // mvprintw(newPlayer->position.y, newPlayer->position.x, "@");
    // move(newPlayer->position.y, newPlayer->position.x);

    return newPlayer;
} // end playerSetup

/* handle input */
Position* handleInput(int input, Player* player)
{
    Position* newPosition;
    newPosition = malloc(sizeof(Position));

    switch(input)
    {
        /* move up*/
        case 'w':
        case 'W':
            newPosition->y = player->position.y - 1;
            newPosition->x = player->position.x;
            break;
        /* move down */
        case 's':
        case 'S':
            newPosition->y = player->position.y + 1;
            newPosition->x = player->position.x;
            break;
        /* move left */
        case 'a':
        case 'A':
                newPosition->y = player->position.y;
                newPosition->x = player->position.x - 1;
                break;
        /* move right*/
        case 'd':
        case 'D':
            newPosition->y = player->position.y;
            newPosition->x = player->position.x + 1;
            break;
        
        default:
            break;
    }

    return newPosition;
} // end handleInput

/* check what is at next position */
int checkPosition(Position* newPosition, Player* player, char** level)
{
    int space;
    switch(mvinch(newPosition->y, newPosition->x))
    {
        case '.':
        case '+':
        case '#':
            playerMove(newPosition, player, level);
            break;
        default:
            move(player->position.y, player->position.x);
            break;
    }
} // end checkPosition

/* move player */
int playerMove(Position* position, Player* player, char** level)
{
    char buffer[2];

    sprintf(buffer, "%c", level[player->position.y][player->position.x]);
    mvprintw(player->position.y, player->position.x, buffer);

    player->position.x = position->x;
    player->position.y = position->y;

    // print player
    mvprintw(player->position.y, player->position.x, "@");

    // moves cursor
    move(player->position.y, player->position.x);
} // end playerMove