#ifndef DRAW_H
#define DRAW_H

#include "main.h"
#include <ncurses.h>

void drawBase(WINDOW* win, Base* bases);
void drawPiece(WINDOW* win, Base* bases);
void drawHand(WINDOW* win, Base* bases, Hand* hand);
void drawWin(WINDOW* win, Base* bases, int use_step);

#endif
