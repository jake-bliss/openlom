#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
#include "../../include/lom/lp64.h"
#include "../../include/lom/nfield.h"
extern char player_table[];
extern GameStateB9 g_5aa12c;
extern VmQ *game_script_vm;
extern int g_5cd2f0;
extern char *g_5cd2f4;
struct Cost5 {
    int r0, r1, r2, r3, g;
};
int GsQ::net_handle_hire_unit(ReqF *q)
{
    int id = q->id;
    int di = q->def;
    char *d;
    if (di >= 0 && di < g_5cd2f0 && g_5cd2f4 != 0)
        d = g_5cd2f4 + ((lom_ix(di * 1000) - 0) / 1000 * 1104 + 0);
    else
        d = 0;
    EntC *e = (EntC *)g_5aa12c.find(id, 2);
    if (e == 0)
        return 0;
    int pi = LOM_LINKIDX(e->get_link());
    char *pl;
    if (pi >= 0 && pi < 16)
        pl = (char *)player_table + ((lom_ix(pi * 0x1d84) - 0) / 7556 * 8384 + 0);
    else
        pl = 0;
    struct Fr {
        int amt;
        int pad1[5];
        int ob; int  oa;
        int pad2[3];
        Cost5 c;
    } f;
    Cost5 &c = f.c;
    e->f441350(di, q->f8, (int *)&c, 1);
    int fl = 0x40;
    PF(pl, int, 3400) -= c.r2;
    PF(pl, int, 5920) |= fl;
    PF(pl, int, 3392) -= c.r0;
    PF(pl, int, 5920) |= fl;
    PF(pl, int, 3404) -= c.r3;
    PF(pl, int, 5920) |= fl;
    Entity *ci = e->f43e7b0();
    if (ci == 0)
        return 0;
    int gold = (*(int *)((char *)(void *)((lom_iptr)(ci) | 0) + (328))) - (c.g >> 8);
    (*(int *)((char *)(void *)((lom_iptr)(ci) | 0) + (328))) = gold;
    if (gold < 0) {
        (*(int *)((char *)(void *)((lom_iptr)(ci) | 0) + (328))) = 0;
        f.amt = -gold;
        ((PlQ *)pl)->f4bfd70(&f.amt);
    }
    int v = q->fc;
    if (v == -1)
        v = lom_cld(8, &(e->location));
    int y = v / g_5ae9c4;
    int x = v % g_5ae9c4;
    int px = x;
    int py = y;
    int blocked = 0;
    MapQ *m = (MapQ *)&map;
    if (m->f4a8430(v) != 0) {
        px = x + 1;
        py = y + 1;
    }
    int loc = m->loc_index(px, py);
    blocked = 0;
    Entity *army = find(m->loc_find_id_of_class(loc, 0), 0);
    if (army != 0) {
        ArmyC tmp;
        tmp.unit_count = 1;
        ((SlotR *)&tmp.slots[0])->unit_slot_init(di, q->f8);
        tmp.f48 = LOM_LINKIDX(e->get_link());
        if (((ArmyG *)army)->f415610(&tmp) == 0)
            blocked = 1;
        ((ArmyQ *)&tmp)->f411760();
    }
    unsigned lf = m->loc_flags(loc);
    unsigned df = PF(d, unsigned, 40);
    if ((lf & df & 0x1c0000) == 0)
        blocked = 1;
    if ((df & 0x80000) && !(df & 0x140000))
        blocked = 1;
    int rx, ry;
    if (blocked != 0) {
        int r = m->f4a6f60(v, df & 0x1c0000);
        if (r < 0)
            r = v;
        rx = r % g_5ae9c4;
        ry = r / g_5ae9c4;
    } else {
        rx = px;
        ry = py;
    }
    int &oa = f.oa, &ob = f.ob;
    if (f480130(rx, ry, PF(pl, int, 5872), di, 0, 0, PF(d, int, 308), &ob, &oa, q->f8, -1) != 0) {
        int tag = PF(this, int, 32064);
        int pay = PF(this, int, 32072);
        if ((char)tag == 6 && !(tag & 0x100)) {
            { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, id); }
            { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, ob); }
            { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, oa); }
            game_script_vm->f4d05e0(PF(this, unsigned, 32064), LOM_SVSTORED(PF(this, int, 32072)));
        }
    }
    PF(this, int, 31508) = 1;
#ifdef __LP64__
lom_dbg_tn("mvw", 7, 0, 0, 0);
#endif
    return 1;
}
