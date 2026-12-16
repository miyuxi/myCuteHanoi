#include "draw.h"

void drawBase(WINDOW* win, Base* bases) {
        for (int i = 0; i < base_num; ++i) {
                mvwaddch(win, bases[i].center_r, bases[i].center_c,
                         bases[i].base_ch);
                for (int j = 1; j <= bases[0].height; ++j) {
                        mvwaddch(win, bases[i].center_r - j, bases[i].center_c,
                                 bases[i].pillar_ch);
                }
                for (int j = 1; j <= bases[0].length / 2 + 1; ++j) {
                        mvwaddch(win, bases[i].center_r, bases[i].center_c - j,
                                 bases[i].base_ch);
                        mvwaddch(win, bases[i].center_r, bases[i].center_c + j,
                                 bases[i].base_ch);
                }
        }
}

void drawPiece(WINDOW* win, Base* bases) {
        for (int i = 0; i < base_num; ++i) {
                int floor = 0;
                while (bases[i].stack[floor] != -1) {
                        mvwaddch(win, bases[i].center_r - (floor + 1),
                                 bases[i].center_c,
                                 '0' + bases[i].stack[floor]);
                        for (int j = 1; j <= bases[i].stack[floor]; ++j) {
                                mvwaddch(win, bases[i].center_r - (floor + 1),
                                         bases[i].center_c - j,
                                         bases[i].piece_ch);
                                mvwaddch(win, bases[i].center_r - (floor + 1),
                                         bases[i].center_c + j,
                                         bases[i].piece_ch);
                        }
                        floor++;
                }
        }
}

void drawHand(WINDOW* win, Base* bases, Hand* hand) {
        if (hand->num == -1) {
                mvwaddch(win,
                         bases[hand->status].center_r - (bases[0].height + 2),
                         bases[hand->status].center_c, hand->hand_ch);
        } else {
                mvwaddch(win,
                         bases[hand->status].center_r - (bases[0].height + 2),
                         bases[hand->status].center_c, '0' + hand->num);
                for (int i = 1; i <= hand->num; ++i) {
                        mvwaddch(win,
                                 bases[hand->status].center_r -
                                     (bases[0].height + 2),
                                 bases[hand->status].center_c - i,
                                 bases[0].piece_ch);
                        mvwaddch(win,
                                 bases[hand->status].center_r -
                                     (bases[0].height + 2),
                                 bases[hand->status].center_c + i,
                                 bases[0].piece_ch);
                }
        }
}

void drawWin(WINDOW* win, Base* bases, int use_step) {
        mvwprintw(win, 1, 1, "you win, use %d step", use_step);
        mvwprintw(win, 2, 1, "theoretically_best: %d",
                  theoretically_best[bases[0].piece_num - 1]);
        if (use_step == theoretically_best[bases[0].piece_num - 1]) {
                mvwprintw(win, 3, 1, "you are awesome");
        } else {
                mvwprintw(win, 3, 1, "keep it up");
        }
}
