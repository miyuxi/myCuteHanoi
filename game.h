#ifndef GAME_H
#define GAME_H

#include "main.h"

int checkWin(Base* bases);
void getPiece(Base* bases, Hand* hand);
void putPiece(Base* bases, Hand* hand);
void goLeft(Hand* hand);
void goRight(Hand* hand);
void makeShowList(Base* bases, Hand* hand, MoveCommand* list, int height,
                  int from, int to, int tmp);
void moveTo(Hand* hand, int from, int to);

#endif
