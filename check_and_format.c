#include "codeproc.h"

///проверка на комментарий///
int is_comment_line(const char *line) {
    while (*line == ' ' || *line == '\t') {
        line++;
    }
    return (strncmp(line, "//", 2) == 0);
}

///проверка на левые пробелы///
int has_left_spaces(const char *line) {
    if (line[0] == ' ' || line[0] == '\t') {
        while (*line == ' ' || *line == '\t') {
            line++;
        }
    
        if (*line != '\0' && *line != '\n' && (!is_comment_line(line))) {
            return 1;
        }
    }
    return 0;
}

//exec команда//
void exec_file(char * const name_file, struct Field *field, struct Dino *dino, FILE *output_file,FILE *code_file) {
    FILE *exec_fp;
    char line[1024];
    int line_number = 0;
    
    exec_fp = fopen(name_file, "r");
    if (exec_fp == NULL) {
        printf("ERROR! Cannot open EXEC file: %s\n", name_file);
        return;
    }

    printf("=== Executing commands from file: %s ===\n", name_file);
    
    int exec_size_defined = 0;
    int exec_start_defined = 0;
    
    while (fgets(line, sizeof(line), exec_fp)) {
        line_number++;
        
        if (is_comment_line(line)) {
            printf("EXEC Line %d: Comment skipped\n", line_number);
            continue;
        }
        
        if (has_left_spaces(line)) {
            printf("ERROR in EXEC at line %d: Left spaces are not allowed: '%s'\n", line_number, line);
            fclose(exec_fp);
            return;
        }
        
        if (strstr(line, "SIZE") == line) {
            printf("ERROR in EXEC: SIZE not allowed inside EXEC\n");
            fclose(exec_fp);
            return;
        }
        else if (strstr(line, "START") == line) {
            printf("ERROR in EXEC: START not allowed inside EXEC\n");
            fclose(exec_fp);
            return;
        }
        else if (strstr(line, "MOVE") == line) {
            move_dino_on_field(line, field, dino, output_file, code_file);
        }
        else if (strstr(line, "JUMP") == line) {
            jump_dino_on_field(line, field, dino, output_file, code_file);
        }
        else if (strstr(line, "PAINT") == line) {
            paint_field(line, field, dino);
        }
        else if (strstr(line, "MOUND") == line) {
            mound_on_field(line, field, dino);
        }
        else if (strstr(line, "DIG") == line) {
            dig_on_field(line, field, dino);
        }
        else if (strstr(line, "GROW") == line) {
            tree_on_field(line, field, dino);
        }
        else if (strstr(line, "CUT") == line) {
            cut_tree(line, field, dino);
        }
        else if (strstr(line, "MAKE") == line) {
            rock_on_field(line, field, dino);
        }
        else if (strstr(line, "PUSH") == line) {
            push_rock(line, field, dino);
        }
        else if (strstr(line, "EXEC") == line) {
            printf("ERROR! Nested EXEC commands are not allowed\n");
            fclose(exec_fp);
            return;
        }
        else if (strstr(line, "LOAD") == line) {
            printf("ERROR! LOAD command not allowed inside EXEC\n");
            fclose(exec_fp);
            return;
        }
        else if (line[0] == ' '){
            continue;
        }
        else {
            printf("ERROR in EXEC at line %d: Unknown command: '%s'\n", line_number, line);
            fclose(exec_fp);
            return;
        }
    }
    
    fclose(exec_fp);
    printf("=== Finished executing file: %s ===\n", name_file);
}

//load команда//
int load_field_from_file(char * const name_file, struct Field *field, struct Dino *dino,FILE *output_file, FILE *code_file) {
    FILE *load_fp;
    char line[1024];
    int line_number = 0;
    
    load_fp = fopen(name_file, "r");
    if (load_fp == NULL) {
        printf("ERROR! Cannot open LOAD file: %s\n", name_file);
        return 0;
    }
    
    printf("Loading field state from commands in: %s\n", name_file);
    
    int size_defined = 0;
    int start_defined = 0;
    
    while (fgets(line, sizeof(line), load_fp)) {
        line_number++;
        
        if (is_comment_line(line)) {
            printf("Line %d: Comment skipped\n", line_number);
            continue;
        }
        
        if (has_left_spaces(line)) {
            printf("ERROR at line %d: Left spaces are not allowed: '%s'\n", line_number, line);
            fclose(load_fp);
            return 0;
        }
        
        if (strstr(line, "SIZE") == line) {
            if (size_defined) {
                printf("ERROR at line %d: SIZE command already used\n", line_number);
                fclose(load_fp);
                return 0;
            }
            
            if (!parse_line_init_field(line, field)) {
                printf("ERROR at line %d: Invalid SIZE command\n", line_number);
                fclose(load_fp);
                return 0;
            }
            
            size_defined = 1;
        }
        else if (strstr(line, "START") == line) {
            if (!size_defined) {
                printf("ERROR at line %d: SIZE must come before START\n", line_number);
                fclose(load_fp);
                return 0;
            }
            
            if (start_defined) {
                printf("ERROR at line %d: START command already used\n", line_number);
                fclose(load_fp);
                return 0;
            }
            
            if (!parse_line_init_dino(line, dino)) {
                printf("ERROR at line %d: Invalid START command\n", line_number);
                fclose(load_fp);
                return 0;
            }
            
            place_dino_on_field(field, dino);
            start_defined = 1;
        }
        else if (strstr(line, "MOVE") == line) {
            int need_count = 2;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before MOVE\n", line_number);
                fclose(load_fp);
                return 0;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 0;
            }
            move_dino_on_field(line, field, dino, output_file,code_file);
        }
        else if (strstr(line, "JUMP") == line) {
            int need_count = 3;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before JUMP\n", line_number);
                fclose(load_fp);
                return 0;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 0;
            }
            jump_dino_on_field(line, field, dino, output_file,code_file);
        }
        else if (strstr(line, "PAINT") == line) {
            int need_count = 2;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before PAINT\n", line_number);
                fclose(load_fp);
                return 0;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 0;
            }
            paint_field(line, field, dino);
        }
        else if (strstr(line, "MOUND") == line) {
            int need_count = 2;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before MOUND\n", line_number);
                fclose(load_fp);
                return 0;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 0;
            }
            mound_on_field(line, field, dino);
        }
        else if (strstr(line, "DIG") == line) {
            int need_count = 2;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before DIG\n", line_number);
                fclose(load_fp);
                return 0;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 0;
            }
            dig_on_field(line, field, dino);
        }
        else if (strstr(line, "GROW") == line) {
            int need_count = 2;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before GROW\n", line_number);
                fclose(load_fp);
                return 0;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 0;
            }
            tree_on_field(line, field, dino);
        }
        else if (strstr(line, "CUT") == line) {
            int need_count = 2;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before CUT\n", line_number);
                fclose(load_fp);
                return 0;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 0;
            }
            cut_tree(line, field, dino);
        }
        else if (strstr(line, "MAKE") == line) {
            int need_count = 2;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before MAKE\n", line_number);
                fclose(load_fp);
                return 0;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 0;
            }
            rock_on_field(line, field, dino);
        }
        else if (strstr(line, "PUSH") == line) {
            int need_count = 2;
            if (!size_defined || !start_defined) {
                printf("ERROR at line %d: SIZE and START must come before PUSH\n", line_number);
                fclose(load_fp);
                return 0;
            }
            if (!count_words(line, need_count)){
                printf("ERROR! too many arguments! LINE: %d", line_number);
                fclose(code_file);
                fclose(output_file);
                return 0;
            }
            push_rock(line, field, dino);
        }
        else if (strstr(line, "EXEC") == line) {
            printf("ERROR at line %d: EXEC not allowed inside LOAD\n", line_number);
            fclose(load_fp);
            return 0;
        }
        else if (strstr(line, "LOAD") == line) {
            printf("ERROR at line %d: Nested LOAD not allowed\n", line_number);
            fclose(load_fp);
            return 0;
        }
        else {
            printf("ERROR at line %d: Unknown command: '%s'\n", line_number, line);
            fclose(load_fp);
            return 0;
        }
    }

    if (!size_defined) {
        printf("ERROR: SIZE command not found in LOAD file\n");
        fclose(load_fp);
        return 0;
    }

    fclose(load_fp);
    
    printf("Field state loaded successfully from commands: %dx%d, dino at (%d, %d)\n", 
           field->width, field->height, dino->x, dino->y);
    return 1;
}

//счет слов//
int count_words(char *const line, int need_count) {
    int count_word = 0;
    char copy[1024]; 
    strcpy(copy, line);
    
    char *token = strtok(copy, " \t\n\r,.;!?");
    while (token != NULL) {
        count_word++;
        token = strtok(NULL, " \t\n\r,.;!?");
    }

    if (count_word > need_count) {
        return 0;
    } else {
        return 1;
    }
}