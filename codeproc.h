#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "dino.h"

struct Field {
    char **tiles;
    int width;
    int height;
};

//Поле//
int init_field(struct Field *, int w, int h);

int parse_line_init_field(char * const, struct Field*);

void write_field_to_file(struct Field* , FILE*);

void print_field(struct Field*);

void place_dino_on_field(struct Field *, struct Dino *);


//Движение//
void move_dino_on_field(char * const, struct Field *, struct Dino *,FILE*,FILE *);

void jump_dino_on_field(char * const, struct Field *, struct Dino *,FILE*,FILE *);

int check_jump_path(struct Field *, struct Dino *, char *, int, int *, int *, FILE *,FILE *);


//покраска//
void paint_field(char * const, struct Field *, struct Dino *);


//Препятствия//
void mound_on_field(char * const, struct Field *, struct Dino *);

void dig_on_field(char * const, struct Field *, struct Dino *);

void tree_on_field(char * const, struct Field *, struct Dino *);

void rock_on_field(char * const, struct Field *, struct Dino *);

void push_rock(char *const, struct Field *, struct Dino *);

void cut_tree(char *const, struct Field *, struct Dino *);

///комментарии///
int is_comment_line(const char *);

///пробелы///
int has_left_spaces(const char *);

//обработка файлов команд//
void exec_file(char *const, struct Field *, struct Dino *, FILE *, FILE *);

int load_field_from_file(char * const, struct Field *, struct Dino *, FILE *, FILE *);

//Проверка команд//
int count_words(char *const, int);