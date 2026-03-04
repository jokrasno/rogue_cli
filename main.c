#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define ROOM_COUNT 6

typedef struct Position
{
    int x;
    int y;
    // TILE_TYPE tile;
} Position;

typedef struct Room
{
    Position position;
    int height;
    int width;
    Position doors[4];
    // Monster** monsters;
    // Item** Items;
} Room;

typedef struct  Player
{
    Position position;
    int health;
    // Room* room;
} Player;

int screenSetup();
Room** mapSetup();
Player* playerSetup();
int handleInput(int input, Player* player);
int playerMove(int y, int x, Player* player);
int checkPosition(int newY, int newX, Player* player);

/* room functions */
Room* createRoom(int x, int y, int height, int width);
int drawRoom(Room* room);
int connectDoors(Position doorOne, Position doorTwo);


int main()
{
    Player* player;
    int ch;

    // game setup
    screenSetup();
    Room** map = mapSetup();

    player = playerSetup();


    /* main game loop */
    while ((ch = getch()) != 'q')
    {
        handleInput(ch, player);
    }

    endwin();

    // cleanup
    for (int i = 0; i < ROOM_COUNT; i++)
    {
        if (map[i] != NULL) free(map[i]);
    }
    free(map);
    free(player);
    map = NULL;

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
Room** mapSetup()
{
    Room** rooms = (Room**)malloc(sizeof(Room*)*ROOM_COUNT); // 6 rooms max
    // mvprintw(13, 13, "--------");
    // mvprintw(14, 13, "|......|");
    // mvprintw(15, 13, "|......|");
    // mvprintw(16, 13, "|......|");
    // mvprintw(17, 13, "|......|");
    // mvprintw(18, 13, "--------");

    rooms[0] = createRoom(13, 13, 6, 8);
    drawRoom(rooms[0]);


    // mvprintw(2, 7, "--------");
    // mvprintw(3, 7, "|......|");
    // mvprintw(4, 7, "|......|");
    // mvprintw(5, 7, "|......|");
    // mvprintw(6, 7, "|......|");
    // mvprintw(7, 7, "--------");
    
    rooms[1] = createRoom(7, 2, 6, 8);
    drawRoom(rooms[1]);

    // mvprintw(10, 30, "------------");
    // mvprintw(11, 30, "|..........|");
    // mvprintw(12, 30, "|..........|");
    // mvprintw(13, 30, "|..........|");
    // mvprintw(14, 30, "|..........|");
    // mvprintw(15, 30, "------------");

    rooms[2] = createRoom(30, 10, 6, 12);
    drawRoom(rooms[2]);

    connectDoors(rooms[0]->doors[3], rooms[2]->doors[1]);
    connectDoors(rooms[1]->doors[2], rooms[0]->doors[0]);

    return rooms;
}

int drawRoom(Room* room)
{
    int x;
    int y;
    // draw top and bottom
    for (x = room->position.x; x < room->position.x + room->width; x++)
    {
        mvprintw(room->position.y, x, "-");                // top
        mvprintw(room->position.y + room->height - 1, x, "-"); // bottom
    }

    // draw floors/side walls
    for (y = room->position.y + 1; y < room->position.y + room->height - 1; y++)
    {
        // draw side walls
        mvprintw(y, room->position.x, "|");
        mvprintw(y, room->position.x + room->width - 1, "|");
        // draw floors
        for (x = room->position.x + 1; x < room->position.x + room->width - 1; x++)
        {
            mvprintw(y, x, ".");
        }
    }

    // draw doors
    mvprintw(room->doors[0].y, room->doors[0].x, "+");
    mvprintw(room->doors[1].y, room->doors[1].x, "+");
    mvprintw(room->doors[2].y, room->doors[2].x, "+");
    mvprintw(room->doors[3].y, room->doors[3].x, "+");

    return 1;
} // end drawRoom

/* Connect Doors*/
int connectDoors(Position doorOne, Position doorTwo)
{
    Position temp;
    Position previous;

    int count = 0;

    temp.x = doorOne.x;
    temp.y = doorOne.y;

    previous = temp;

    while (1)
    {
        // step left
        if ((abs((temp.x - 1) - doorTwo.x) < abs(temp.x - doorTwo.x)) && (mvinch(temp.y, temp.x - 1) == ' '))
        {
            previous.x = temp.x;
            temp.x = temp.x - 1;
        }

        // step right
        else if ((abs((temp.x + 1) - doorTwo.x) < abs(temp.x - doorTwo.x)) && (mvinch(temp.y, temp.x + 1) == ' '))
        {
            previous.x = temp.x;
            temp.x = temp.x + 1;
        }

        // step  down
        else if ((abs((temp.y + 1) - doorTwo.y) < abs(temp.y - doorTwo.y)) && (mvinch(temp.y + 1, temp.x) == ' '))
        {
            previous.y = temp.y;
            temp.y = temp.y + 1;
        }

        // step  up
        else if ((abs((temp.y - 1) - doorTwo.y) < abs(temp.y - doorTwo.y)) && (mvinch(temp.y - 1, temp.x) == ' '))
        {
            previous.y = temp.y;
            temp.y = temp.y - 1;
        }
        else 
        {
            // no steps taken back yet
            if (count == 0)
            {
                temp = previous;
                count++;
                continue;
            }
            else {
                return 0;
            }
        }

        mvprintw(temp.y, temp.x, "#");

        getch();
    }


    return 1;
} // end connectDoors


Room* createRoom(int x, int y, int height, int width)
{
    Room* newRoom;
    newRoom = (Room*)malloc(sizeof(Room));

    newRoom->position.x = x;
    newRoom->position.y = y;
    newRoom->height = height;
    newRoom->width = width;

    srand(time(NULL));


    // top door
    newRoom->doors[0].x = (rand() % (width - 2)) + x + 1;
    newRoom->doors[0].y = y;

    // left door
    newRoom->doors[1].x = x;
    newRoom->doors[1].y = (rand() % (height - 2)) + y + 1;

    // bottom door
    newRoom->doors[2].x = (rand() % (width - 2)) + x + 1;
    newRoom->doors[2].y = y + height - 1;

    // right door
    newRoom->doors[3].x = x + width - 1;
    newRoom->doors[3].y = (rand() % (height - 2)) + y + 1;


    return newRoom;
}

/* player setup */
Player* playerSetup()
{
    Player* newPlayer;
    newPlayer = (Player *)malloc(sizeof(Player));

    newPlayer->position.x = 14;
    newPlayer->position.y = 14;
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
            newY = player->position.y - 1;
            newX = player->position.x;
            break;
        /* move down */
        case 's':
        case 'S':
            newY = player->position.y + 1;
            newX = player->position.x;
            break;
        /* move left */
        case 'a':
        case 'A':
                newY = player->position.y;
                newX = player->position.x - 1;
                break;
        /* move right*/
        case 'd':
        case 'D':
            newY = player->position.y;
            newX = player->position.x + 1;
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
        case '+':
        case '#':
            playerMove(newY, newX, player);
            break;
        default:
            move(player->position.y, player->position.x);
            break;
    }

}

/* move player */
int playerMove(int y, int x, Player* player)
{
    mvprintw(player->position.y, player->position.x, ".");

    player->position.x = x;
    player->position.y = y;

    // print player
    mvprintw(player->position.y, player->position.x, "@");

    // moves cursor
    move(y, x);
}