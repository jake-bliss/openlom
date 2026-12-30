struct G7Tri {
    void * a;
    void * b;
    void * c;
    void mount_sprites_free();
};
struct GS6 {
    unsigned char pad0[18476];
    City3 *make_city(int x, int y, int a, int b);  
    int make_bldg(int x, int y, int *p);
};
