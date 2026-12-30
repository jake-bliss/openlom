#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/add_spell_rec.h"
struct Elem172 : AddSpellRec {
    Elem172() __asm__("__ZN10S_5435c446C1Ev");
    ~Elem172() __asm__("__lom_thisret___Z14cls4_count_decv");
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
};
struct Reg4 {
    void reg(int *c) __asm__("__ZN9PairTable4initEPK9PairEntry");
};
extern Reg4 g_5848c0;
extern Reg4 g_584748;
extern Reg4 spell_info_field_table;
extern int spell_def_field_entries;
extern int g_584a38;
extern int g_5848c8;
struct Pool172 {
    int f0;
    char lom_gap_0[4]; int count;
    Elem172 *arr;
    void clear() __asm__("__ZN4Self20spell_def_table_freeEv");
    int spell_def_table_alloc(int n);
};
int Pool172::spell_def_table_alloc(int n)
{
    g_5848c0.reg(&spell_def_field_entries);
    g_584748.reg(&g_584a38);
    spell_info_field_table.reg(&g_5848c8);
    if (n < 1)
        return 0;
    clear();
    arr = new Elem172[n];
    if (arr == 0)
        return 0;
    lom_cst(8, &(count),  (n));
    lom_cst(8, &(f0),  (0));
    return 1;
}
