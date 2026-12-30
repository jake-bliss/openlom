#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/types/script_push.h"
extern VmQ *game_script_vm;
extern int g_5cd2f0;
extern char *g_5cd2f4;
void BldB9::f4485c0()
{LOM_UNSHIFTED("src/eng/4485c0_bldg_helper_4485c0.cpp: view parted type: A:__ZN5BldB97f4485c0Ev:t + 0x0 as T:Entity@src/eng/4485c0_bldg_helper_4485c0.cpp");
    int k;
    int x, y;
    ScriptValue sv;
    if (lom_cld(8, &(owner)) == 0)
        return;
    k = 0;
    if (LOM_UCOUNT(lom_cld ( 8 , & ( owner ) )) <= 0)
        return;
    do {
        int off = LOM_UOFF(k);
        SlotQ *s0 = (SlotQ *)(lom_cld(8, &(owner)) + off + 0xc4);
        int id = *(int *)s0;
        char *e;
        if (id >= 0 && id < g_5cd2f0 && g_5cd2f4 != 0)
            e = g_5cd2f4 + ((lom_ix(id * 1000) - 0) / 1000 * 1104 + 0);
        else
            e = 0;
        if (e != 0 && PF(e, int, 56) == 3) {
            int t = PF(e, int, 456);
            if ((t == 1 || t == 0 || t == 2) && s0->f521fc0() >= 0x15) {
                SlotQ *s = (SlotQ *)( ( lom_cld ( 8 , &PF(this, int, 144 ) )) + off + 0xc4);
                if (s->unit_get_special_effect(3) == 0) {
                    ((SlotQ *)( ( lom_cld ( 8 , &PF(this, int, 144 ) )) + off + 0xc4))->unit_set_special_effect(3, 1);
                    PF(this, int, 144);
                    (*(int *)((char *)((lom_cld(8, &PF(this, int, 144))) + (off) + 0xc4 + (int)lom_slot_in((0xd4) - 0xc4)) + (0))) += 0x28a00;
                    ((SlotQ *)( ( lom_cld ( 8 , &PF(this, int, 144 ) )) + off + 0xc4))->f522000(&x, &y);
                    int d = x - f504f00(0xc, 0x14);
                    ((SlotQ *)( ( lom_cld ( 8 , &PF(this, int, 144 ) )) + off + 0xc4))->f527d00(0x98, d);
                    if (generic_event_proc != 0) {
                        LOM_PUSH_FIELDS(game_script_vm, (1), lom_unit_realid(stationed_army()));
                        LOM_PUSH_FIELDS(game_script_vm, (1), k);
                        LOM_PUSH_FIELDS(game_script_vm, (1), 3);
                        game_script_vm->f4d09a0(generic_event_proc, LOM_GPAY(g_5a7d88), -2);
                        VmQ *vm = game_script_vm;
                        VM_POP_INTO(vm, sv);
                        switch (sv.tag & 0xff) {
                        case 1: case 2: case 4:
                            break;
                        default:
                            vm->throw_error(0xe);
                        }
                    }
                }
            }
        }
        (*(int *)((char *)((lom_cld(8, &PF(this, int, 144)))) + ((off) + 0xc4 + (int)lom_slot_in((0xd0) - 0xc4)))) = 0;
        k++;
    } while (k < lom_unit_count(stationed_army()));
}
