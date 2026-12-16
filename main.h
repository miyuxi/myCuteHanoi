#ifndef MAIN_H
#define MAIN_H

#include <ncurses.h>

#define InitWin()                                                              \
        initscr();                                                             \
        cbreak();                                                              \
        noecho();                                                              \
        keypad(stdscr, TRUE);                                                  \
        nodelay(stdscr, TRUE);                                                 \
        curs_set(0);

#define InitBox() {.rows = 25, .cols = 63}
#define InitHand() {.num = -1, .status = 0, .hand_ch = '@'}

#define push(ba, num)                                                          \
        do {                                                                   \
                (ba)->stack[(ba)->top++] = (num);                              \
                (ba)->stack[(ba)->top] = -1;                                   \
        } while (0)

#define base_num 3

extern const int theoretically_best[8];

typedef struct {
        int rows, cols;
} Box;

typedef struct {
        int length;
        int height;
        int* stack;
        int top;
        int center_r, center_c;
        char pillar_ch;
        char base_ch;
        char piece_ch;
        int piece_num;
} Base;

typedef struct {
        int num;
        int status;
        char hand_ch;
} Hand;

typedef enum {
        held = ' ',
        left = 'a',
        right = 'd',
        restart = 'r',
        quit = 'q'
} Key;

typedef struct {
        int from;
        union {
                int to;
                int top;
        };
} MoveCommand;
typedef enum { game_mode = 1000, show_mode } Mode;

void InitBase(Box* box, Base* ba, int cnt, int piece_num);

#endif
