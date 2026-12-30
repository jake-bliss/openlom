struct G6Sc {
    int x, y, w, h, id;
    int crop_clipped_bounds(int *r, int px, int py);
    int crop_rect(int *r, int px, int py);
    unsigned f493a70();
    int crop_draw(G6Pl *src, int px, int py, int a4, int a5);
};
