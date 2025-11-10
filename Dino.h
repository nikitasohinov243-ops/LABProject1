struct Dino {
    int x,y;
    char ch;
    char cell_under;
};

int init_dino(struct Dino *, int x, int y);

int parse_line_init_dino(char * const, struct Dino*);