#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "codeproc.h"
#include "dino.h"

int main(int argn, char *args[]){
    if (argn < 3){
        printf("Wrong arguments! Usage: %s input.txt output.txt\n", args[0]);
        return 1;
    }

    FILE *code_file = fopen(args[1], "r");
    FILE *output_file = fopen(args[2], "w");

    if (code_file == NULL){
        printf("Unable to open input file: %s\n", args[1]);
        return 1;
    }

    if (output_file == NULL){
        printf("Unable to create output file: %s\n", args[2]);
        fclose(code_file);
        return 1;
    }

    char line[1024];
    struct Field field;
    struct Dino dino;
    
    int size_defined = 0;
    int start_defined = 0;
    int line_number = 0; 
    
    // Чтение и обработка файла
    while (fgets(line, sizeof(line), code_file)) {
        line_number++;
        
        if (is_comment_line(line)) {
            printf("Line %d: Comment skipped\n", line_number);
            continue;
        }
        
        if (has_left_spaces(line)) {
            printf("ERROR at line %d: Left spaces are not allowed: '%s'\n", line_number, line);
            fclose(code_file);
            fclose(output_file);
            return 1;
        }
        if (strstr(line, "LOAD") == line) {
            int need_count = 3;
            if (line_number > 1 || size_defined || start_defined) {
                printf("ERROR at line %d: LOAD must be the first command and on first line\n", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            
            char filename[256];
            if (sscanf(line, "LOAD %255s", filename) == 1) {
                if (load_field_from_file(filename, &field, &dino, output_file,code_file)) {
                    size_defined = 1;
                    start_defined = 1;
                } else {
                    fclose(code_file);
                    fclose(output_file);
                    return 1;
                }
            } else {
                printf("ERROR! Expected 'LOAD filename'\n");
                fclose(code_file);
                fclose(output_file);
                return 1;
            }

            continue;
        }

        if (strstr(line, "SIZE") == line) {
            if (size_defined) {
                printf("ERROR at line %d: SIZE command already used\n", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            
            if (!parse_line_init_field(line, &field)) {
                printf("ERROR at line %d: Invalid SIZE command\n", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            
            size_defined = 1;
        }
        
        else if (strstr(line, "START") == line) {
            if (!size_defined) {
                printf("ERROR at line %d: SIZE must come before START\n", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            
            if (start_defined) {
                printf("ERROR at line %d: START command already used\n", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            
            if (!parse_line_init_dino(line, &dino)) {
                printf("ERROR at line %d: Invalid START command\n", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            
            place_dino_on_field(&field, &dino);
            start_defined = 1;
        }
        else if (strstr(line, "MOVE") == line) {
            int need_count = 2;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before MOVE\n", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            move_dino_on_field(line, &field, &dino, output_file,code_file);
        }
        else if (strstr(line, "JUMP") == line) {
            int need_count = 3;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before JUMP\n", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            jump_dino_on_field(line, &field, &dino, output_file,code_file);
        }
        else if (strstr(line, "PAINT") == line) {
            int need_count = 2;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before PAINT\n", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            paint_field(line, &field, &dino);
        }
        else if (strstr(line, "MOUND") == line) {
            int need_count = 2;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before MOUND\n", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            mound_on_field(line, &field, &dino);
        }
        else if (strstr(line, "DIG") == line) {
            int need_count = 2;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before DIG\n", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            dig_on_field(line, &field, &dino);
        }
        else if (strstr(line, "GROW") == line) {
            int need_count = 2;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before GROW\n", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            tree_on_field(line, &field, &dino);
        }
        else if (strstr(line, "CUT") == line) {
            int need_count = 2;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before CUT\n", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            cut_tree(line, &field, &dino);
        }
        else if (strstr(line, "MAKE") == line) {
            int need_count = 2;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before MAKE\n", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            rock_on_field(line, &field, &dino);
        }
        else if (strstr(line, "PUSH") == line) {
            int need_count = 2;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before PUSH\n", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            push_rock(line, &field, &dino);
        }
        else if (strstr(line, "EXEC") == line) {
            int need_count = 3;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before EXEC\n", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 1;
            }
            
            char filename[256];
            if (sscanf(line, "EXEC %255s", filename) == 1) {
                exec_file(filename, &field, &dino, output_file,code_file);
            } else {
                printf("ERROR! Expected 'EXEC filename'\n");
            }
        }
        else if (line[0] == ' '){
            continue;
        }

        else {
            printf("ERROR at line %d: Unknown command: '%s'\n", line_number, line);
            fclose(code_file);
            fclose(output_file);
            return 1;
        }
    }

    if (!size_defined) {
        printf("ERROR: SIZE command not found in file\n");
        fclose(code_file);
        fclose(output_file);
        return 1;
    }

    write_field_to_file(&field, output_file);

    print_field(&field);

    fclose(code_file);
    fclose(output_file);

    return 0;
}