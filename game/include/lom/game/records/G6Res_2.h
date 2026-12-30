struct G6Res {
    int *data;
    int cnt;
    int cap;
    int sprite_ref_palette_array_alloc(int);
    lom_iptr sprite_ref_palette_get(int);
    int sprite_ref_palette_add(char *);
};
