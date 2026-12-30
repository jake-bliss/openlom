#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) Elem30 {
    char b[0x30];
    Elem30() __asm__("__ZN10S_75d4237cC1Ev");
    ~Elem30() __asm__("__lom_thisret___Z17tsprite_count_decv");
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
char lom_gap_0[40]; };
struct Reg50 {
    void reg(int *c) __asm__("__ZN9PairTable4initEPK9PairEntry");
};
extern Reg50 terrain_sprite_type_field_table;
extern int g_5d2d68;
struct Pool30 {
    int count;
    int f4;
    Elem30 *arr;
    void clear() __asm__("__ZN7T50d1a023tsprite_type_table_freeEv");
    int tsprite_type_table_alloc(int n);
};
int Pool30::tsprite_type_table_alloc(int n)
{
    terrain_sprite_type_field_table.reg(&g_5d2d68);
    if (n < 1)
        return 0;
    clear();
    arr = new Elem30[n];
    if (arr == 0)
        return 0;
    count = n;
    f4 = 0;
    return 1;
}
