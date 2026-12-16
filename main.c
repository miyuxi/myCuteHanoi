#include "main.h"
#include "draw.h"
#include "game.h"
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

const int theoretically_best[8] = {1, 3, 7, 15, 31, 63, 127, 255};

int main(int argc, char* argv[]) {
        /*** arg ***/
        int piece_num = 3;
        Mode mode = game_mode;
        int show_step = 1;
        MoveCommand* MoveCommandList = NULL;
        if (argc >= 2 && argc <= 3) {
                char input_c = argv[1][0];
                if (input_c >= '1' && input_c <= '8') {
                        piece_num = input_c - '0';
                }
                if (argc == 3) {
                        input_c = argv[2][0];
                        if (input_c == 'h') {
                                mode = show_mode;
                        }
                }
        }
        /*** init ***/
        InitWin();
        if (mode == game_mode) {
                timeout(100);
        }
        Box box = InitBox();
        Base bases[base_num];
        for (int i = 0; i < base_num; ++i) {
                InitBase(&box, &bases[i], i, piece_num);
        }
        Hand hand = InitHand();

        if (mode == show_mode) {
                MoveCommandList =
                    malloc(sizeof(MoveCommand) *
                           (theoretically_best[piece_num - 1] + 1));
                MoveCommandList[0].top = 1;
                makeShowList(bases, &hand, MoveCommandList, piece_num, 0, 2, 1);
        }

        int use_step = 0;

        WINDOW* win = newwin(box.rows, box.cols, 0, 0);
        wrefresh(win);

        int ch = -1;
        while (1) {
                werase(win);
                box(win, 0, 0);
                drawBase(win, bases);
                drawPiece(win, bases);
                drawHand(win, bases, &hand);
                if (checkWin(bases)) {
                        drawWin(win, bases, use_step);
                }
                wrefresh(win);

                ch = getch();
                switch (mode) {
                case game_mode:
                        switch (ch) {
                        case held:
                                if (hand.num == -1) {
                                        // 拿
                                        getPiece(bases, &hand);
                                } else {
                                        // 放
                                        putPiece(bases, &hand);
                                        use_step++;
                                }
                                break;
                        case left:
                                goLeft(&hand);
                                break;
                        case right:
                                goRight(&hand);
                                break;
                        }
                        break;
                case show_mode:
                        if (show_step <= theoretically_best[piece_num - 1]) {
                                moveTo(&hand, hand.status,
                                       MoveCommandList[show_step].from);
                                getPiece(bases, &hand);
                                moveTo(&hand, MoveCommandList[show_step].from,
                                       MoveCommandList[show_step].to);
                                putPiece(bases, &hand);
                                use_step++;
                                show_step++;
                                sleep(1);
                        }
                        break;
                }
                switch (ch) {
                case restart:
                        show_step = 1;
                        use_step = 0;
                        hand.status = 0;
                        hand.num = -1;
                        for (int i = 0; i < 3; ++i) {
                                bases[i].top = 0;
                                bases[i].stack[0] = -1;
                        }
                        for (int i = bases[0].piece_num; i >= 1; --i) {
                                push(&bases[0], i);
                        }
                        break;
                case quit:
                        for (int i = 0; i < 3; ++i) {
                                free(bases[i].stack);
                        }
                        if (mode == show_mode) {
                                free(MoveCommandList);
                        }
                        delwin(win);
                        endwin();
                        return 0;
                        break;
                default:
                        break;
                }
        }
}

void InitBase(Box* box, Base* ba, int cnt, int piece_num) {
        ba->length = 17;
        ba->height = 10;
        ba->stack = malloc(sizeof(int) * (ba->height + 1));
        ba->top = 0;
        ba->center_r = box->rows - (box->rows / 2 - ba->height / 2 - 1);
        ba->center_c = box->cols / 6 + cnt * (box->cols / 3);
        ba->pillar_ch = '|';
        ba->base_ch = '#';
        ba->piece_ch = '=';
        ba->piece_num = piece_num;
        if (cnt == 0) {
                for (int i = ba->piece_num; i >= 1; --i) {
                        push(ba, i);
                }
        } else {
                ba->stack[ba->top] = -1;
        }
}
