#ifndef ROGUE_H
#define ROGUE_H

#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define ROOM_COUNT 6

typedef struct Level
{
    char** tiles;
    int level;
    int numRooms;
    struct Room** rooms;
    struct Monster ** monsters;
    int numMonsters;
} Level;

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

/* level/map functions */
char** saveLevelPositions() ;
Level* createLevel(int levelNum);

/* player functions */
Player* playerSetup();
Position* handleInput(int input, Player* player);
int playerMove(Position* position, Player* player, char** level);
int checkPosition(Position* newPosition, Player* player, char** level);

/* room functions */
Room** roomSetup();
Room* createRoom(int x, int y, int height, int width);
int drawRoom(Room* room);
int connectDoors(Position doorOne, Position doorTwo);

#endif