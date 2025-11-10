#include "codeproc.h"

///Создание поля///
int init_field(struct Field *field, int w, int h) {
    field->width = w;
    field->height = h;
    
    char **rows = calloc(h, sizeof(char*));
    if (rows == NULL) {
        return 0;
    }

    for (int i = 0; i < h; ++i) {
        rows[i] = calloc(w, sizeof(char));
        if (rows[i] == NULL) {
            for (int j = 0; j < i; ++j) {
                free(rows[j]);
            }
            free(rows);
            return 0;
        }
    }
    
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            rows[y][x] = '_';
        }
    }
    
    field->tiles = rows;
    return 1;
}

///Проверка и считывание ширины и высоты поля///
int parse_line_init_field(char * const line, struct Field * field){
    int x, y;
    int need_count = 3;
    if (count_words(line, need_count)){
        if (sscanf(line, "SIZE %d %d", &x, &y) == 2) {
            if (x>=0 && y>=0){
                init_field(field, x, y);
                return 1;
            } else {
                printf("ERROR!coordinate must be positive\n");
                return 0;
            }
        }
        printf("ERROR! Write 'SIZE' followed by width and height.\n");
        return 0;
    }
    printf("ERROR! too many arguments!\n");
    return 0;
}

///печать поля в консоли///
void print_field(struct Field* field) {
    for (int y = 0; y < field->height; ++y) {
        for (int x = 0; x < field->width; ++x) {
            printf("%c", field->tiles[y][x]);
        }
        printf("\n");
    }
}

/// размещение динозавра на поле ///
void place_dino_on_field(struct Field *field, struct Dino *dino){
        if(dino->x >= 0 && dino->x < field->width){
            if(dino->y >= 0 && dino->y < field->height){
                dino->cell_under = field->tiles[dino->y][dino->x];
                field->tiles[dino->y][dino->x] = dino->ch;
            }else{
                printf("ERROR! Y coordinate %d out of bounds\n", dino->y);
            }
        }else{
            printf("ERROR! X coordinate %d out of bounds\n", dino->x);
        }
    }

///печать поля в файле///
void write_field_to_file(struct Field* field, FILE* output_file){
    if (field == NULL || output_file == NULL) {
        printf("ERROR: NULL pointer in write_field_to_file\n");
        return;
    }

    
    for (int y = 0; y < field->height; ++y) {
        for (int x = 0; x < field->width; ++x) {
            fputc(field->tiles[y][x], output_file);
        }
        fputc('\n', output_file);
    }
}

///покраска///
void paint_field(char * const line, struct Field * field, struct Dino *dino){
    char color;

    if (sscanf(line, "PAINT %c", &color) == 1){
        if (color >= 'a' && color <= 'z'){
            dino->cell_under = color;
            field->tiles[dino->y][dino->x] = color;
            printf("Cell painted with '%c' at (%d, %d)\n", color, dino->x, dino->y);
        }else{
            printf("ERROR! Color must be lowercase letter a-z, got: '%c'\n", color);
        }
    } else {
        printf("ERROR! Expected 'PAINT letter'\n");
    }
}
