#include <ncurses.h>
#include <stdlib.h>

typedef struct  Player
{
    int xPosition;
    int yPosition;
    int health;
} Player;

int screenSetup();
int mapSetup();
Player* playerSetup();
int handleInput(int input, Player* player);
int playerMove(int y, int x, Player* player);
int checkPosition(int newY, int newX, Player* player);

int main()
{
    Player* player;
    int ch;

    // game setup
    screenSetup();
    mapSetup();

    player = playerSetup();

    /* main game loop */
    while ((ch = getch()) != 'q')
    {
        handleInput(ch, player);
    }
    endwin();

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

/* map setup */
int mapSetup()
{
    mvprintw(13, 13, "--------");
    mvprintw(14, 13, "|......|");
    mvprintw(15, 13, "|......|");
    mvprintw(16, 13, "|......|");
    mvprintw(17, 13, "|......|");
    mvprintw(18, 13, "--------");

    mvprintw(2, 7, "--------");
    mvprintw(3, 7, "|......|");
    mvprintw(4, 7, "|......|");
    mvprintw(5, 7, "|......|");
    mvprintw(6, 7, "|......|");
    mvprintw(7, 7, "--------");

    mvprintw(10, 30, "------------");
    mvprintw(11, 30, "|..........|");
    mvprintw(12, 30, "|..........|");
    mvprintw(13, 30, "|..........|");
    mvprintw(14, 30, "|..........|");
    mvprintw(15, 30, "------------");

}

/* player setup */
Player* playerSetup()
{
    Player* newPlayer;
    newPlayer = (Player *)malloc(sizeof(Player));

    newPlayer->xPosition = 14;
    newPlayer->yPosition = 14;
    newPlayer->health = 10;

    playerMove(14, 14, newPlayer);

    return newPlayer;
}

/* handle input */
int handleInput(int input, Player* player)
{
    int newY;
    int newX;
    switch(input)
    {
        /* move up*/
        case 'w':
        case 'W':
            newY = player->yPosition - 1;
            newX = player->xPosition;
            break;
        /* move down */
        case 's':
        case 'S':
            newY = player->yPosition + 1;
            newX = player->xPosition;
            break;
        /* move left */
        case 'a':
        case 'A':
                newY = player->yPosition;
                newX = player->xPosition - 1;
                break;
        /* move right*/
        case 'd':
        case 'D':
            newY = player->yPosition;
            newX = player->xPosition + 1;
            break;
        
        default:
            break;
    }

    checkPosition(newY, newX, player);
}

/* check what is at next position */
int checkPosition(int newY, int newX, Player* player)
{
    int space;
    switch(mvinch(newY, newX))
    {
        case '.':
            playerMove(newY, newX, player);
            break;
        default:
            move(player->yPosition, player->xPosition);
            break;
    }

}

/* move player */
int playerMove(int y, int x, Player* player)
{
    mvprintw(player->yPosition, player->xPosition, ".");

    player->xPosition = x;
    player->yPosition = y;

    // print player
    mvprintw(player->yPosition, player->xPosition, "@");

    // moves cursor
    move(y, x);
}