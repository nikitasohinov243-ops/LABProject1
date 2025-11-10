#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "codeproc.h"
#include "dino.h"

int main(int argn, char *args[]){
    if (argn < 3){
        printf("Wrong arguments!\n");
        return 1;
    }

    FILE *code_file = fopen(args[1], "r");
    FILE *output_file = fopen(args[2], "w");

    if (code_file == NULL){
        printf("Unable to open file %s", args[1]);
        fclose(output_file);
        fclose(code_file);
        return 1;
    }

    if (output_file == NULL){
        printf("Unable to open file %s", args[2]);
        fclose(output_file);
        fclose(code_file);
        return 1;
    }


    char line[1024];
    fgets(line, sizeof(line), code_file);
    struct Dino dino;
    struct Field field;

    int config = parse_line_init_field(line, &field);
    if (config == 0){
        printf("NO FIELD CREATED\n");
        fclose(output_file);
        fclose(code_file);
        return 1;
    }

    if(fgets(line, sizeof(line), code_file)){
        if(parse_line_init_dino(line, &dino)){
            place_dino_on_field(&field,&dino);
        }
    }

    while (fgets(line, sizeof(line), code_file)) {
        if (strstr(line, "MOVE") == line) {
            move_dino_on_field(line, &field, &dino, output_file);
        }
        else if (strstr(line, "JUMP") == line) {
            jump_dino_on_field(line, &field, &dino, output_file);
        }
        else if (strstr(line, "PAINT") == line) {
            paint_field(line, &field, &dino);
        }
        else if (strstr(line, "MOUND") == line) {
            mound_on_field(line, &field, &dino);
        }
        else if (strstr(line, "DIG") == line) {
            dig_on_field(line, &field, &dino);
        }
    }

    print_field(&field);

    write_field_to_file(&field, output_file);

    fclose(code_file);
    fclose(output_file);

    return 0;
}