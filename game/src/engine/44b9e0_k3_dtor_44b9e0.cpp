#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/pooled_records.h"
struct G2dRecV {
    ~G2dRecV() __asm__("__ZN6G2dRecD2Ev"); virtual void scalar_dtor_slot(unsigned);
    int kind; char lom_gap_0[4]; int  f8; char lom_gap_1[4]; int  fc; char lom_gap_2[4]; int  f10;
};
struct G2dK3v : G2dRecV {
    char lom_gap_0[4]; int cnt[12];
    G2dNode *head[6];
    int ncols;
    ~G2dK3v(); virtual void scalar_dtor_slot(unsigned);
    virtual int wr(void *) __asm__("__ZN5G2dK37f44bad0EPv");
    virtual int rd(void *) __asm__("__ZN5G2dK37f44bbc0EPv");
};
extern "C" void lom_sdtor_G2dK3v(void *, unsigned) __asm__("__ZN5G2dK37f44b9b0Ej");
void G2dK3v::scalar_dtor_slot(unsigned lom_fl) { lom_sdtor_G2dK3v(this, lom_fl); }
G2dK3v::~G2dK3v()
{
    for (int i = 0; i < 6; i++)
        g_5d2f50.unit_effect_list_free_chain(head[i]);
}
