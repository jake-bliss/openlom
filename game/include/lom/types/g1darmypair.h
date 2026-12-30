#pragma once

struct G1DArmyPair {
    ArmyC a; ArmyC  b;
    int u[15];
    char lom_gap_0[4]; int v[15];
    int w0; int  w1; int  w2;
    G1DArmyPair();
    ~G1DArmyPair();
    int autocalc_count_units_with_fate(int, int, unsigned *);
    int autocalc_set_unit_fate(int, int, int);
    int autocalc_get_unit_fate(int, int, int *);
    ArmyC *f42f630(int, int, int, int *, ArmyC *, int);
};
