struct S12Core {
    char p[0x700];
    int go(S12Src *src);
    void pixel16_to_rgb(int *r, int *g, int *b, unsigned short v);
};
