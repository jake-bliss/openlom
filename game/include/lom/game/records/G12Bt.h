struct G12Bt {
    unsigned char pad000[1024];
    void f52b640(int);
    void sel_select_city(int);
    void sel_select_building(int);
    void sel_select_terrain_sprite(int);
};
struct __attribute__((aligned(8))) G2cGuid {
    int field000;
    char lom_gap_0[4]; int field004;
    char lom_gap_1[4]; int field008;
    char lom_gap_2[4]; int field00c;
};
struct G4CRs {
    int f47b920(int, int, int);
};
struct G5ImpO {
    int field000;
    int field004;
    int field008;
    unsigned fl;                 
    int field010;
    int field014;
    void button_set_pressed(int);
};
struct G5ImpP {
    int field000[4];
    int field010;
    unsigned char pad014[36];
    int f497b00(int, int);
};
struct G5ObjU {
    int field000;
    int field004;
    int field008;
    int ac;
    int field010;
    void f4983a0(lom_iptr, int, int, lom_iptr);
    void f4983c0(lom_iptr, int);
};
