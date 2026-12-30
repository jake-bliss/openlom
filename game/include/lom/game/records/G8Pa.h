#pragma once
struct G8Pa {
    int cap;
    char lom_gap_0[4]; int cnt;
    char **data;
    G8Pa * ptr_array_ctor();
    void ptr_array_free_thunk();
    void ptr_array_free();
    int * ptr_array_at(int i);
    int f4c3b20(lom_iptr a);
    int f4c3b60(int i);
};
