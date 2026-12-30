#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap5.h"

#include "../../include/lom/game/army/turn_lists.h"
extern G1CListC g_5aeed0;
struct G1CBody40f0b0 {
    int w[19];
};
#ifdef __LP64__
extern "C" void lom_brain_pack(const void *node, int *w)
{
    const G1CNodeC *n = (const G1CNodeC *)node;
    w[0] = n->f00;
    (LOM_UNSHIFTED("src/eng/40f0b0_champion_brain_receive.cpp:11: []: object of unknown layout"), w[1]) = n->f04;
    (LOM_UNSHIFTED("src/eng/40f0b0_champion_brain_receive.cpp:12: []: object of unknown layout"), w[2]) = n->f08;
    (LOM_UNSHIFTED("src/eng/40f0b0_champion_brain_receive.cpp:13: []: object of unknown layout"), w[3]) = n->f0c;
    (LOM_UNSHIFTED("src/eng/40f0b0_champion_brain_receive.cpp:14: []: object of unknown layout"), w[4]) = n->f10;
    (LOM_UNSHIFTED("src/eng/40f0b0_champion_brain_receive.cpp:15: []: object of unknown layout"), w[5]) = lom_cld(8, &(n->c14));
    (LOM_UNSHIFTED("src/eng/40f0b0_champion_brain_receive.cpp:16: []: object of unknown layout"), w[6]) = lom_cld(8, &(n->c18));
    for (int i = 0; i < 10; i++)
        w[7 + i] = n->arr[i];
    (LOM_UNSHIFTED("src/eng/40f0b0_champion_brain_receive.cpp:19: []: object of unknown layout"), w[17]) = n->cnt;
    (LOM_UNSHIFTED("src/eng/40f0b0_champion_brain_receive.cpp:20: []: object of unknown layout"), w[18]) = n->f48;
}
#endif
int __stdcall champion_brain_receive(G1CBody40f0b0 *src)
{
    G1CNodeC n;
#ifdef __LP64__
    __builtin_memset((void *)&n, 0, sizeof n);
    n.f00 = src->w[0];
    n.f04 = src->w[1];
    n.f08 = src->w[2];
    n.f0c = src->w[3];
    n.f10 = src->w[4];
    n.c14 = src->w[5];
    n.c18 = src->w[6];
    for (int i = 0; i < 10; i++)
        n.arr[((lom_cm(lom_offmap5_v, lom_offmap5_s, 5, 28 + lom_ix(i) * 4) - 40) / 4)] = src->w[7 + i];
    n.cnt = src->w[17];
    n.f48 = src->w[18];
#else
    *(G1CBody40f0b0 *)&n = *src;
#endif
    if (n.f10 & 2)
        g_5aeed0.champion_brain_list_remove(n.f04);
    else
        g_5aeed0.champion_brain_list_set(&n);
    return 1;
}
