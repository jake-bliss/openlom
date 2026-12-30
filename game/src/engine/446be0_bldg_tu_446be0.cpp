#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/bldg_unit.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/nfield.h"
#include "../../include/lom/types/army_unit.h"
struct __attribute__((aligned(8))) CT {
    char p[LOM_SZ(0x20, 64)];
    int kind;
};
struct SlotP {
    CT *ct() __asm__("__ZN5G11Id20unit_type_get_recordEv");
};
struct Self : BldgUnit {
    int *bldg_tu_446be0(int *out);
};
int *Self::bldg_tu_446be0(int *out)
{
    Entity *b = building_get_city();
    if (b != 0) {
        if (b->get_link() == get_link() && (*(int *)((char *)(void *)((lom_iptr)(b) | 0) + (304))) <= 0)
            lom_cst(8, &(PF(this, int, 136)),  (0));
    }
    if (stationed_army() == 0) {
        *out = ( lom_cld ( 8 , & PF(this, int, 136 ) ));
        return out;
    }
    int i = stationed_army()->army_tu_4154e0(f58, 0);
    if (i < 0 || i >= lom_unit_count(stationed_army()))
        i = 0;
    CT *ct = ((SlotP *)(((int)lom_uslot_off(i) - 0xc4) + 0xc4 + (lom_cld(8, &PF(this, int, 144)))))->ct();
    int v;
    switch (f58) {
    case 9:
        if (ct->kind != 0)
            v = 0;
        else
            v = (*(int *)((char *)((((int)lom_uslot_off(i) - 0xc4)) + 0xc4 + (int)lom_slot_in((0xd4) - 0xc4) + (lom_cld(8, &PF(this, int, 144)))) + (0)));
        break;
    case 10:
        if (ct->kind != 1)
            v = 0;
        else
            v = (*(int *)((char *)((((int)lom_uslot_off(i) - 0xc4)) + 0xc4 + (int)lom_slot_in((0xd4) - 0xc4) + (lom_cld(8, &PF(this, int, 144)))) + (0)));
        break;
    case 12:
        if (ct->kind != 2)
            v = 0;
        else
            v = (*(int *)((char *)((((int)lom_uslot_off(i) - 0xc4)) + 0xc4 + (int)lom_slot_in((0xd4) - 0xc4) + (lom_cld(8, &PF(this, int, 144)))) + (0)));
        break;
    default:
        v = 0;
    }
    int cur = PF(this, int, 136);
    double dv = v;
    int cap = (int)(dv * (f5c * 0.1));
    if (cur < cap) {
        cur += (int)(dv * 0.01) * f5c;
        if (cur > cap)
            cur = cap;
    }
    if (b != 0) {
        if (b->get_link() == get_link() && (*(int *)((char *)(void *)((lom_iptr)(b) | 0) + (304))) <= 0)
            cur = 0;
    }
    *out = cur;
    return out;
}
