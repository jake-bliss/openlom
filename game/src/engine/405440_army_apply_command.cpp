extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/army_unit.h"

#include "../../include/lom/lp64.h"
extern GameScript *game_script_vm;
extern int g_5a7c5c;
extern int g_5a7c60;
struct G1AE5 : Entity {
    void army_exit_site() __asm__("__ZN8G1CArmyC14army_exit_siteEv");
    int f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    void f4176d0(int) __asm__("__ZN7A4176d014army_tu_4176d0Ei");
    int f4c2330() __asm__("__ZN1S1fEv$0add5e03");
    void f5070a0() __asm__("__ZN5G11Fa24army_flag29_apply_5070a0Ev");
    void f417800(int *) __asm__("__ZN5ArmyX14army_tu_417800El");
    int f506100() __asm__("__ZN5G11Af25army_is_moving_stealthilyEv");
    int f5071c0(int) __asm__("__ZN5G11Ia25army_is_visible_to_playerEi");
    int f420560() __asm__("__ZN4Self14army_tu_420560Ev");
    int f41cdf0(int *) __asm__("__ZN5ArmyH19army_can_cast_spellEPi");
    void f411ba0(void *) __asm__("__ZN5ArmyX14army_tu_411ba0Ei");
    void f4193e0(int);
    void f41efa0(int) __asm__("__ZN5Ent4114army_set_stateEi");
};
struct G1AB5 {
    int f4f20e0() __asm__("__ZN5E3Ord18order_apply_4f20e0Ev");
};
struct G1AS5 {
    int *f4057d0(int *, Entity *, Entity *) __asm__("__lom_abi_dff9f9e504");
    int f4058e0(int *) __asm__("__ZN6G1AOrd28army_load_order_from_commandEPi");
};
struct G1AGs : GameState {
    int army_apply_command(int *m);
};
int G1AGs::army_apply_command(int *m)
{
    G1AE5 *e = (G1AE5 *)lookup_army(m[0], 0x2f);
    if (e == 0)
        return 0;
    if ((e->flags & 0x1c00000) != 0) {
        e->army_exit_site();
#ifdef __LP64__
        if (m[1] == 0x16) {
            if (PF(m, int, 0x29) == m[0])
                PF(m, int, 0x29) = lom_cld ( 8 , & ( e->id) ) ;
            if (PF(m, int, 0x59) == m[0])
                PF(m, int, 0x59) = lom_cld ( 8 , & ( e->id) ) ;
        }
#else
        if (m[1] == 0x16) {
            if (PF(m, int, 0x1d) == m[0])
                PF(m, int, 0x1d) = e->id;
            if (PF(m, int, 0x35) == m[0])
                PF(m, int, 0x35) = e->id;
        }
#endif
        m[0] = lom_cld(8, &(e->id));
    }
    if (e->f420580() != 0) {
        if (g_state.f47c9e0_call(e->owner) != 0 && g_rec_5a8078[local_player_record_index].state == 3) {
            if (m[1] == 0x11 && e->f4c2330() > 0) {
                e->army().f5cc = 0xffff;
                lom_cst(8, &(e->flags),  (e->flags | 0x20000000));
                e->army().f5d4 = 0;
                e->f5070a0();
            }
            int c = e->army().f68;
            if (c == 0x18)
                return 0;
            if (m[1] != 0x18 && (c == 0x11 || c == 0x32))
                return 0;
        }
        e->f417800(m);
        if (m[3] >= 0)
            e->army().f548 = m[3];
    } else {
        e->f4176d0(0);
    }
    unsigned fl = e->flags;
    unsigned f2 = fl & 0xffffff7d;
    lom_cst(8, &(e->flags),  (f2));
    switch (m[1]) {
    case 0x14:
        lom_cst(8, &(e->flags),  (f2 | 0x800));
        e->f4176d0(0);
        return 1;
    case 6: {
        if (e->f506100() == 0) {
            lom_cst(8, &(e->flags),  (e->flags | 0x20000000));
            e->army().f5cc = 0xffff;
            e->army().f5d4 = 0;
        }
        e->f5070a0();
        G1AE5 *o = (G1AE5 *)lookup_army(m[2], 0x2f);
        if (o != 0 && e->f5071c0(o->owner) != 0 && g_state.map.chebyshev(e->location, o->location) <= 4)
            PF(e, char, 233) = 1;
        break;
    }
    case 0x1a:
        if ((f2 & 0x20000000) != 0) {
            e->army().f5cc = 0;
            lom_cst(8, &(e->flags),  (f2 & 0xdfffffff));
            return 1;
        }
        lom_cst(8, &(e->flags),  (f2 | 0x20000000));
        e->army().f5cc = 0xffff;
        e->army().f5d4 = 0;
        e->f5070a0();
        return 1;
    case 0x17:
        if ((PF(e, unsigned, 448) & 0x200000) != 0) {
            lom_cst(8, &(PF(e, unsigned, 448)),  (PF(e, unsigned, 448) & 0xffdfffff));
            lom_cst(8, &(e->flags),  (f2 | 0x2000000));
            e->f41efa0(0xd);
            GameScript *vm = game_script_vm;
            int id = e->id;
            VM_PUSH_LOCALVAL(vm, 1, id);
            game_script_vm->exec_checked(g_5a7c5c, LOM_GPAY(g_5a7c60), -1);
        }
        return 1;
    case 0x16:
        if (e->f420560() != 0) {
            int *p = (int *)((char *)m + 0x11);
            if (e->f41cdf0(p) != 0) {
#ifndef __LP64__
                e->f411ba0(PF(m, void *, 0x39));
#else
                e->f411ba0((void *)(long)lom_cld(8, &(p[(20)])));
#endif
                PF(e, G1ABody, 256) = *(G1ABody *)p;
                if (((G1AB5 *)p)->f4f20e0() == 0)
                    e->vslot11();
            }
            return 1;
        }
        break;
    case 0x19:
        if (g_state.f47c9e0_call(e->owner) != 0) {
            Entity *o = lookup_army(m[2], 0x2f);
            if (o != 0 && (PF(o, unsigned char, 232) & 0x10) != 0)
                o = (Entity *)((G1AS5 *)&e->army().f68)->f4057d0(m, e, o);
            PF(o, unsigned char, 232) |= 0x10;
        }
        break;
    }
    lom_cst(8, &(e->flags),  (e->flags & 0xfffbbfff));
    return ((G1AS5 *)&e->army().f68)->f4058e0(m);
}
