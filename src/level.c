#include "rogue.h"

// typedef struct level
// {
//     char** tiles;
//     int numRooms;
//     struct Room** rooms;
//     struct Monster ** monsters;
//     int numMonsters;
// } level;

/* create a level */
Level* createLevel(int levelNum)
{
    Level* newLevel;
    newLevel = (Level*)malloc(sizeof(Level));

    newLevel->level = levelNum;
    newLevel->numRooms = ROOM_COUNT; // HARDCODED FOR NOW
    newLevel->rooms = roomSetup();

    return newLevel;
}

/* room setup */
Room** roomSetup()
{
    Room** rooms = (Room**)malloc(sizeof(Room*)*ROOM_COUNT); // 6 rooms max

    rooms[0] = createRoom(13, 13, 6, 8);
    drawRoom(rooms[0]);

    rooms[1] = createRoom(7, 2, 6, 8);
    drawRoom(rooms[1]);

    rooms[2] = createRoom(30, 10, 6, 12);
    drawRoom(rooms[2]);

    connectDoors(rooms[0]->doors[3], rooms[2]->doors[1]);
    connectDoors(rooms[1]->doors[2], rooms[0]->doors[0]);

    return rooms;
} // end roomSetup

char** saveLevelPositions() 
{
    int x, y;
    char** positions;
    positions = (char**)malloc(sizeof(char*)*50);

    for (y = 0; y < 50; y++)
    {
        positions[y] = (char*)malloc(sizeof(char) * 100);
        for (x = 0; x < 100; x++)
        {
            positions[y][x] = mvinch(y,x);
        }
    }

    return positions;
}