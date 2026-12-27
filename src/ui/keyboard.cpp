#include "ui/keyboard.hpp"

#include <curses.h>

int readKey() {
    const int key = getch();
#ifdef __PDCURSES__
    // ncurses does this by itself.
    if (key == KEY_RESIZE) resize_term(0, 0);
#endif
    return key;
}
