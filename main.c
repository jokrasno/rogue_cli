#include <ncurses.h>

int main()
{
    screenSetup();
}

int screenSetup()
{
    initscr();
    printw("Hellow world!");
    noecho();
    refresh();
    return 0;
}