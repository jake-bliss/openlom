#pragma once

struct J2Qe {
    int id;
    char flag;
};

struct J2Ar : G8Ar {
    void quest_list_clear();
};

struct __attribute__((aligned(8))) J2Loc {
    int a;
    char lom_gap_0[4]; unsigned flags;
};
