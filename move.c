#include "codeproc.h"

///обработка движений///
void move_dino_on_field(char * const line, struct Field *field, struct Dino *dino, FILE *output_file,FILE *code_file) {
    char direction[10];

    if (sscanf(line, "MOVE %10s", direction) == 1) {
        int target_x = dino->x;
        int target_y = dino->y;
        
        if (strcmp(direction, "UP") == 0) {
            target_y = (dino->y - 1 + field->height) % field->height;
        } 
        else if (strcmp(direction, "DOWN") == 0) {
            target_y = (dino->y + 1) % field->height;
        } 
        else if (strcmp(direction, "LEFT") == 0) {
            target_x = (dino->x - 1 + field->width) % field->width;
        } 
        else if (strcmp(direction, "RIGHT") == 0) {
            target_x = (dino->x + 1) % field->width;
        } 
        else {
            printf("ERROR! Unknown direction: %s\n", direction);
            return;
        }
        
        char target_cell = field->tiles[target_y][target_x];
            
        if (target_cell == '%') {
            printf("ERROR! Dino fell into pit at (%d, %d)! Game over.\n", target_x, target_y);
            fprintf(output_file, "GAME OVER! Dino fell into pit at (%d, %d)\n", target_x, target_y);
            fclose(output_file);
            fclose(code_file);
            exit(1);
        }
        else if (target_cell == '^') {
            printf("WARNING! Cannot move into mound at (%d, %d). Command ignored.\n", target_x, target_y);
            return;
        }

        int old_x = dino->x;
        int old_y = dino->y;

        field->tiles[old_y][old_x] = dino->cell_under;

        dino->x = target_x;
        dino->y = target_y;
        dino->cell_under = target_cell;

        field->tiles[dino->y][dino->x] = dino->ch;

        printf("Dino moved %s to (%d, %d)\n", direction, dino->x, dino->y);
    } else {
        printf("ERROR! Expected 'MOVE direction'\n");
    }
}

///прыжок динозавра///
void jump_dino_on_field(char * const line, struct Field *field, struct Dino *dino, FILE *output_file,FILE *code_file) {
    char direction[15];
    int steps;

    if (sscanf(line, "JUMP %15s %d", &direction, &steps) == 2) {
        if (steps <= 0) {
            printf("ERROR! Jump steps must be positive\n");
            return;
        }
        
        int old_x = dino->x;
        int old_y = dino->y;
        int final_x, final_y;///для n///
        
        int full_jump = check_jump_path(field, dino, direction, steps, &final_x, &final_y, output_file, code_file);

        field->tiles[old_y][old_x] = dino->cell_under;///цвет///
        
        dino->x = final_x;
        dino->y = final_y;
        dino->cell_under = field->tiles[dino->y][dino->x];///цвет///
        field->tiles[dino->y][dino->x] = dino->ch;
        
        if (full_jump) {
            printf("Dino jumped %s %d steps to (%d, %d)\n", direction, steps, dino->x, dino->y);
        }
        
    } else {
        printf("ERROR! Expected 'JUMP direction steps'\n");
    }
}

///проверка пути прыжка на гору и яму///
int check_jump_path(struct Field *field, struct Dino *dino, char *direction, int steps, int *final_x, int *final_y, FILE *output_file,FILE *code_file) {
    int current_x = dino->x; /// для n ///
    int current_y = dino->y; /// для n ///
    
    for (int i = 1; i <= steps; i++) {
        if (strcmp(direction, "UP") == 0) {
            current_y = (dino->y - i + field->height) % field->height;
        }
        else if (strcmp(direction, "DOWN") == 0) {
            current_y = (dino->y + i) % field->height;
        }
        else if (strcmp(direction, "LEFT") == 0) {
            current_x = (dino->x - i + field->width) % field->width;
        }
        else if (strcmp(direction, "RIGHT") == 0) {
            current_x = (dino->x + i) % field->width;
        }
        
        char cell = field->tiles[current_y][current_x];
        
        if (cell == '^') {
            if (strcmp(direction, "UP") == 0) current_y = (current_y + 1) % field->height;
            else if (strcmp(direction, "DOWN") == 0) current_y = (current_y - 1 + field->height) % field->height;
            else if (strcmp(direction, "LEFT") == 0) current_x = (current_x + 1) % field->width;
            else if (strcmp(direction, "RIGHT") == 0) current_x = (current_x - 1 + field->width) % field->width;

            if (field->tiles[current_y][current_x] == '%') {
                printf("ERROR! Dino fell into pit at (%d, %d) after hitting mound! Game over.\n", current_x, current_y);
                fprintf(output_file, "GAME OVER! Dino fell into pit at (%d, %d) after hitting mound\n", current_x, current_y);
                fclose(output_file);
                fclose(code_file);
                exit(1);
            }
            
            *final_x = current_x;
            *final_y = current_y;
            
            printf("WARNING! Jump stopped by mound. Landed at (%d, %d)\n", current_x, current_y);
            return 0;
        }

        else if (cell == '%' && i == steps) {
            printf("ERROR! Dino fell into pit at (%d, %d)! Game over.\n", current_x, current_y);
            fprintf(output_file, "GAME OVER! Dino fell into pit at (%d, %d) during jump\n", current_x, current_y);
            fclose(output_file);
            fclose(code_file);
            exit(1);
        }
    }

    *final_x = current_x;
    *final_y = current_y;
    return 1;
}