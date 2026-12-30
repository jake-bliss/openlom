struct G5Ui {
    lom_win lw;
    G5UiMem m;                 
    lom_iptr x0; int x1;
    G5Ui();
    ~G5Ui();
    int dialog_allocate_items(int n);
    void dialog_clear_items();
    void dialog_free_items();
    int dialog_has_items();
    void dialog_destroy_items();
    lom_iptr dialog_item_at(int i);
    int dialog_add_blank_item();
    int dialog_set_item(int i, unsigned a, int b, int c, int d, lom_iptr e, int f, lom_iptr g, int h, lom_iptr j);
    int dialog_add_item(unsigned a, int b, int c, int d, lom_iptr e, int f, lom_iptr g, int h, lom_iptr i);
    void *dialog_find_widget_at(int x, int y, int *out, lom_iptr z);
    int *dialog_background_image();
    int dialog_set_info(int a, int px, int py, int p4, lom_iptr p5, int p6, lom_iptr p7, int p8, lom_iptr p9, int p10, lom_iptr p11);
};
