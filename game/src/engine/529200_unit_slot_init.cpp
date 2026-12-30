#include "../../include/lom/unit.h"
static const int lom_cn0[] = {0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,120,128};
#include "../../include/lom/maps/offmap19.h"

#include "../../include/lom/game/core/pools.h"
int G12Sl::unit_slot_init(int id, unsigned fl)
{
    char *rec;
    G12Un *u;
    if (id < 0 || id >= g_5cd2ec.cnt || g_5cd2ec.arr == 0)
        rec = 0;
    else
        rec = (char *)g_5cd2ec.arr + ((lom_ix(id * 1000) - 0) / 1000 * 1104 + 0);
    if (rec == 0)
        return 0;
    if (def != 0)
        return 0;
    lom_cst(8, &(f00),  (id));
    lom_cst(8, &(flags),  (fl));
    if ((*(unsigned *)(rec + (40)) & 0x400) != 0)
        lom_cst(8, &(flags),  (fl | 0x200000));
    if ((*(unsigned *)(rec + (40)) & 0x400000) != 0)
        flags |= 0x400000;
    if ((*(unsigned *)(rec + (40)) & 0x800000) != 0)
        flags |= 0x800000;
    f04 = *(int *)(rec + (312));
    if (g_rec_5a8078[local_player_record_index].state != 3)
        f04 = *(int *)(rec + (380)) * f04;
    f10 = 0;
    f0c = *(int *)(rec + (308));
    if (*(int *)(rec + (64)) >= 0) {
        def = (G12Def *)g12_44b4f0(*(int *)(rec + (64)));
        if (def != 0 && *(int *)(rec + (64)) == 0)
#ifdef __LP64__
            lom_cst(8, &(((G12Un *)def)->amt[0]),  (*(int *)(rec + (444))));
#else
            ((int *)def)[5] = *(int *)(rec + 0x158);
#endif
    }
    if (*(int *)(rec + (380)) > 1 && g_rec_5a8078[local_player_record_index].state != 3) {
        if (def != 0)
            return 0;
        u = g12_44b4f0(3);
        def = (G12Def *)u;
        int n = *(int *)(rec + (380));
        int i = 0;
        u->count = n;
        if (0 < n) {
            do {
                lom_cst(lom_cnw(lom_cn0, 17, (char *)&(u->amt[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(i) * 4) - 40) / 4)]) - (char *)(u->amt) + 40), &(u->amt[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(i) * 4) - 40) / 4)]),  (*(int *)(rec + (312))));
                u->lists[i] = 0;
                i++;
            } while (i < u->count);
        }
    }
    g_5cd18c.polymorph_table_record_unit(this);
    return 1;
}
#ifdef __LP64__
extern "C" long lom_slot4c_stride(void)
{
    return (long)sizeof(G12Slot);
}
extern "C" int lom_unit_count(void *u)
{
    return ((G12Army *)u)->count;
}
extern "C" int lom_unit_cur(void *u)
{LOM_UNSHIFTED("src/eng/43e910_building_enum_possible.cpp: view unknown step: A:_lom_unit_cur:0 + 0x0 as A:__ZN5G12Sl7f529140Ev:t");
    return *(&((G12Army *)u)->count + (2));
}
extern "C" long lom_uslot_off(int i)
{
    return (long)__builtin_offsetof(G12Army, slots) + (long)i * (long)sizeof(G12Slot);
}
extern "C" long lom_slot_in(int v)
{
    if (v < 0x28) {
        switch (v) {
        case 0x00: return __builtin_offsetof(G12Sl, f00);
        case 0x04: return __builtin_offsetof(G12Sl, f04);
        case 0x08: return __builtin_offsetof(G12Sl, f08);
        case 0x0c: return __builtin_offsetof(G12Sl, f0c);
        case 0x10: return __builtin_offsetof(G12Sl, f10);
        case 0x14: return __builtin_offsetof(G12Sl, def);
        case 0x18: return __builtin_offsetof(G12Sl, eff);
        case 0x1c: return __builtin_offsetof(G12Sl, f1c);
        case 0x20: return __builtin_offsetof(G12Sl, f20);
        case 0x24: return __builtin_offsetof(G12Sl, flags);
        }
        return v;
    }
    if (v < 0x48)
        return (long)__builtin_offsetof(G12Sl, p28) + (v - 0x28);
    return (long)__builtin_offsetof(G12Sl, f48) + (v - 0x48);
}
#endif
