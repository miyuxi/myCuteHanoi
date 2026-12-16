#include "game.h"
#include "main.h"

int checkWin(Base* bases) {
        for (int i = 0; i < bases[0].piece_num; ++i) {
                if (bases[2].stack[i] != bases[0].piece_num - i) {
                        return 0;
                }
        }
        return 1;
}

void getPiece(Base* bases, Hand* hand) {
        if (bases[hand->status].top != 0) {
                hand->num =
                    bases[hand->status].stack[bases[hand->status].top - 1];
                bases[hand->status].top--;
                bases[hand->status].stack[bases[hand->status].top] = -1;
        }
}

void putPiece(Base* bases, Hand* hand) {
        if (bases[hand->status].top == 0 ||
            bases[hand->status].stack[bases[hand->status].top - 1] >
                hand->num) {
                push(&bases[hand->status], hand->num);
                hand->num = -1;
        }
}

void goLeft(Hand* hand) {
        if (hand->status > 0) {
                hand->status--;
        }
}
void goRight(Hand* hand) {
        if (hand->status < 2) {
                hand->status++;
        }
}

void makeShowList(Base* bases, Hand* hand, MoveCommand* list, int height,
                  int from, int to, int tmp) {
        if (height == 1) {
                // printf("form %d to %d\n", from, to);
                list[list[0].top].from = from;
                list[list[0].top].to = to;
                list[0].top++;
                return;
        }
        makeShowList(bases, hand, list, height - 1, from, tmp, to);
        // printf("form %d to %d\n", from, to);
        list[list[0].top].from = from;
        list[list[0].top].to = to;
        list[0].top++;
        makeShowList(bases, hand, list, height - 1, tmp, to, from);
}

void moveTo(Hand* hand, int from, int to) {
        switch (from) {
        case 0:
                if (to == 1) {
                        goRight(hand);
                } else if (to == 2) {
                        goRight(hand);
                        goRight(hand);
                }
                break;
        case 1:
                if (to == 0) {
                        goLeft(hand);
                } else if (to == 2) {
                        goRight(hand);
                }
                break;
        case 2:
                if (to == 1) {
                        goLeft(hand);
                } else if (to == 0) {
                        goLeft(hand);
                        goLeft(hand);
                }
                break;
        }
}
