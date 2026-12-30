struct S12Core {
    char p[0x700];
    int go(S12Src *src);
    void pixel16_to_rgb(int *r, int *g, int *b, unsigned short v) __asm__("__ZN6G4CPix14pixel16_to_rgbEPjS0_S0_j");
};
