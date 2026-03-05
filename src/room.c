#include "rogue.h"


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
} // end createRoom