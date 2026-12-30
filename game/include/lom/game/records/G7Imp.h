#pragma once
struct G7Imp {
    char p00[0x3c];
    char lom_gap_0[60]; G7Imp *next;
    G7Imp() __asm__("__ZN4G6SwC1Ev");
    void imp_player_reset() __asm__("__ZN4G6Sw16imp_player_resetEv");
    void f49c900() __asm__("__ZN4G6SwD1Ev");
    G7Imp *imp_player_scalar_dtor(unsigned char fl);
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3ef, 0); }
};
