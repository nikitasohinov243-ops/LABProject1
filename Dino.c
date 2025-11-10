#include "Dino.h"
#include "codeproc.h"
#include <stdio.h>

///координаты динозавра///
int init_dino(struct Dino * dino, int x, int y) {
    if (dino == NULL){
        return 0;
    }

    dino->x = x;
    dino->y = y;
    dino->ch = '#';
    dino->cell_under = '_';
    return 1;
}

/// Проверка и считывание координат динозавра ///
int parse_line_init_dino(char *const line, struct Dino* dino) {
    int x, y;
    int need_count = 3;
    if (count_words(line, need_count)){
        if (sscanf(line, "START %d %d", &x, &y) == 2) {
            if (x >= 0 && y >= 0){
                return init_dino(dino, x, y);
            } else {
                printf("ERROR! Write positive dinosaur coordinates(X and Y).\n");
                return 0;
            }
        }
        printf("ERROR! Write 'START' followed by dinosaur coordinates.\n");
        return 0;
    }
    printf("ERROR! too many arguments!\n");
    return 0;
}