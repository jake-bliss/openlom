#pragma once
struct G1DImpObj {
    static void *operator new(__SIZE_TYPE__) __asm__("__Z16imp_player_allocv");
    G1DImpObj() __asm__("__ZN4G6SwC1Ev");
    ~G1DImpObj(); virtual void scalar_dtor_slot(unsigned);
    void imp_player_set_imp(lom_iptr) __asm__("__ZN4G6Sw18imp_player_set_impEP4G6Ho");
    void imp_player_set_sequence(unsigned) __asm__("__ZN4G6Sw23imp_player_set_sequenceEi");
    void f49ab90(int) __asm__("__ZN4G6Sn7f49ab90Ei");
    int f49b450(void *, int *) __asm__("__ZN4E2Sn7sn_loadEPhPi");
    void imp_free() __asm__("__ZN4G6Sn8imp_freeEv");
    char pad[0x3c];
char lom_gap_0[60]; };
