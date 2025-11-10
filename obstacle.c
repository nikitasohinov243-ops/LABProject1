#include "codeproc.h"

///гора///
void mound_on_field(char * const line, struct Field *field, struct Dino *dino) {
    char direction[15];
    
    if (sscanf(line, "MOUND %s", &direction) == 1) {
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

        if (target_x == dino->x && target_y == dino->y) {
            printf("ERROR! Cannot create mound under dino\n");
            return;
        }
        
        char target_cell = field->tiles[target_y][target_x];

        if (target_cell == '%') {
            field->tiles[target_y][target_x] = '_';
            printf("Mound filled the pit at (%d, %d)\n", target_x, target_y);
        }
        else if (target_cell == '_' || (target_cell >= 'a' && target_cell <= 'z')) {
            field->tiles[target_y][target_x] = '^';
            printf("Mound created at (%d, %d)\n", target_x, target_y);
        }
        else {
            printf("ERROR! Cannot create mound on existing object: '%c'\n", target_cell);
        }
    } else {
        printf("ERROR! Expected 'MOUND direction'\n");
    }
}

///яма///
void dig_on_field(char * const line, struct Field *field, struct Dino *dino) {
    char direction[15];
    
    if (sscanf(line, "DIG %s", &direction) == 1) {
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
        
        if (target_x == dino->x && target_y == dino->y) {
            printf("ERROR! Cannot dig under dino\n");
            return;
        }
        
        char target_cell = field->tiles[target_y][target_x];

        if (target_cell == '^') {
            printf("ERROR! Cannot dig through mound\n");
            return;
        }
        else if (target_cell == '_' || (target_cell >= 'a' && target_cell <= 'z')) {
            field->tiles[target_y][target_x] = '%';
            printf("Pit dug at (%d, %d)\n", target_x, target_y);
        }
        else if (target_cell == '%') {
            printf("ERROR! Pit already exists at (%d, %d)\n", target_x, target_y);
        }
        else {
            printf("ERROR! Cannot dig here: '%c'\n", target_cell);
        }
    } else {
        printf("ERROR! Expected 'DIG direction'\n");
    }
}
//дерево//
void tree_on_field(char * const line, struct Field *field, struct Dino *dino){
    char direction[15];
    
    if (sscanf(line, "GROW %s", &direction) == 1) {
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
        
        if (target_x == dino->x && target_y == dino->y) {
            printf("ERROR! Cannot GROW under dino\n");
            return;
        }
        
        char target_cell = field->tiles[target_y][target_x];

        if (target_cell == '^') {
            printf("ERROR! Cannot tree through mound\n");
            return;
        }
        if (target_cell == '%') {
            printf("ERROR! Cannot GROW tree on dig\n");
            return;
        }
        else if (target_cell == '_') {
            field->tiles[target_y][target_x] = '&';
            printf("Grow tree at (%d, %d)\n", target_x, target_y);
        }
        else if (target_cell == '&') {
            printf("ERROR! Tree already exists at (%d, %d)\n", target_x, target_y);
        }
        else {
            printf("ERROR! Cannot GROW here: '%c'\n", target_cell);
        }
    } else {
        printf("ERROR! Expected 'GROW direction'\n");
    }
}

//камень//
void rock_on_field(char * const line, struct Field *field, struct Dino *dino){
    char direction[15];
    
    if (sscanf(line, "MAKE %s", &direction) == 1) {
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
        
        if (target_x == dino->x && target_y == dino->y) {
            printf("ERROR! Cannot MAKE rock under dino\n");
            return;
        }
        
        char target_cell = field->tiles[target_y][target_x];

        if (target_cell == '^') {
            printf("ERROR! Cannot MAKE rock through mound\n");
            return;
        }
        if (target_cell == '%') {
            printf("ERROR! Cannot MAKE rock on dig\n");
            return;
        }
        else if (target_cell == '_') {
            field->tiles[target_y][target_x] = '@';
            printf("MAKE rock at (%d, %d)\n", target_x, target_y);
        }
        else if (target_cell == '@') {
            printf("ERROR! rock already exists at (%d, %d)\n", target_x, target_y);
        }
        else {
            printf("ERROR! Cannot MAKE here: '%c'\n", target_cell);
        }
    } else {
        printf("ERROR! Expected 'MAKE direction'\n");
    }
}

void push_rock(char * const line, struct Field *field, struct Dino *dino) {
    char direction[15];
    
    if (sscanf(line, "PUSH %s", direction) == 1) {
        int rock_x = dino->x;
        int rock_y = dino->y;
        int push_x, push_y;
        char color_cell = '_';

        if (strcmp(direction, "UP") == 0) {
            rock_y = (dino->y - 1 + field->height) % field->height;
            push_x = 0;
            push_y = -1;
        } 
        else if (strcmp(direction, "DOWN") == 0) {
            rock_y = (dino->y + 1) % field->height;
            push_x = 0;
            push_y = 1;
        } 
        else if (strcmp(direction, "LEFT") == 0) {
            rock_x = (dino->x - 1 + field->width) % field->width;
            push_x = -1;
            push_y = 0;
        } 
        else if (strcmp(direction, "RIGHT") == 0) {
            rock_x = (dino->x + 1) % field->width;
            push_x = 1;
            push_y = 0;
        } 
        else {
            printf("ERROR! Unknown direction: %s\n", direction);
            return;
        }
        
        if (field->tiles[rock_y][rock_x] != '@') {
            printf("ERROR! No rock to push at (%d, %d)\n", rock_x, rock_y);
            return;
        }

        int target_x = (rock_x + push_x + field->width) % field->width;
        int target_y = (rock_y + push_y + field->height) % field->height;

        char target_cell = field->tiles[target_y][target_x];
        

        if (target_cell == '^' || target_cell == '&' || target_cell == '@') {
            printf("ERROR! Cannot push rock - obstacle at (%d, %d)\n", target_x, target_y);
            return;
        }
        
        if (target_cell == '%') {
            field->tiles[target_y][target_x] = '_';
            field->tiles[rock_y][rock_x] = '_';
            printf("Rock pushed into pit at (%d, %d). Pit filled.\n", target_x, target_y);
        }

        else if (target_cell == '_') {
            field->tiles[rock_y][rock_x] = '_';
            field->tiles[target_y][target_x] = '@';
            printf("Rock pushed from (%d, %d) to (%d, %d)\n", rock_x, rock_y, target_x, target_y);
        }
        else {
            printf("ERROR! Cannot push rock to cell '%c' at (%d, %d)\n", target_cell, target_x, target_y);
        }
        
    } else {
        printf("ERROR! Expected 'PUSH direction'\n");
    }
}

void cut_tree(char * const line, struct Field *field, struct Dino *dino) {
    char direction[15];
    
    if (sscanf(line, "CUT %s", direction) == 1) {
        int tree_x = dino->x;
        int tree_y = dino->y;

        if (strcmp(direction, "UP") == 0) {
            tree_y = (dino->y - 1 + field->height) % field->height;
        } 
        else if (strcmp(direction, "DOWN") == 0) {
            tree_y = (dino->y + 1) % field->height;
        } 
        else if (strcmp(direction, "LEFT") == 0) {
            tree_x = (dino->x - 1 + field->width) % field->width;
        } 
        else if (strcmp(direction, "RIGHT") == 0) {
            tree_x = (dino->x + 1) % field->width;
        } 
        else {
            printf("ERROR! Unknown direction: %s\n", direction);
            return;
        }
        
        if (field->tiles[tree_y][tree_x] != '&') {
            printf("ERROR! No rock to push at (%d, %d)\n", tree_x, tree_y);
            return;
        }

        int target_x = (tree_x + field->width) % field->width;
        int target_y = (tree_y + field->height) % field->height;
        
        char target_cell = field->tiles[target_y][target_x];
        
        if (target_cell == '^' || target_cell == '%' || target_cell == '@') {
            printf("ERROR! Cannot cut obstacle at (%d, %d)\n", target_x, target_y);
            return;
        }

        else if (target_cell == '&') {
            field->tiles[target_y][target_x] = '_';
            printf("Cut tree from (%d, %d)\n", tree_x, tree_y);
        }
        
    } else {
        printf("ERROR! Expected 'PUSH direction'\n");
    }
}