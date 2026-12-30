#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
extern VmQ *game_script_vm;
extern int reset_unit_modifiers_proc;
extern int g_5a7cf8;
extern int special_building_proc;
extern int g_5cd2f0;
extern char *g_5cd2f4;
void BldB9::f4473e0()
{LOM_UNSHIFTED("src/eng/4473e0_bldg_tu_4473e0.cpp: view parted base: T:BldB9@src/eng/4473e0_bldg_tu_4473e0.cpp + 0x0 as T:Entity@src/eng/4473e0_bldg_tu_4473e0.cpp");
    int k;
    int x, y, t;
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
        if (e != 0 && PF(e, int, 56) == 0 && PF(e, int, 456) != 8) {
            t = 0;
            s0->unit_get_attr_total(0x2e, &t);
            if ((*(int *)((char *)((lom_cld(8, &PF(this, int, 144))) + (off) + 0xc4 + (int)lom_slot_in((0xd0) - 0xc4)) + (0))) >= t) {
                ((SlotQ *)( ( lom_cld ( 8 , &PF(this, int, 144 ) )) + off + 0xc4))->f522000(&x, &y);
                int d = y - x;
                ((SlotQ *)( ( lom_cld ( 8 , &PF(this, int, 144 ) )) + off + 0xc4))->unit_set_special_effect(0, 1);
                if (d > 0 && ((SlotQ *)( ( lom_cld ( 8 , &PF(this, int, 144 ) )) + off + 0xc4))->f528320(d) != 0) {
                    { VmQ *vm = game_script_vm; do { ScriptValue _v; _v.tag = (1); lom_sv_put(_v, (lom_unit_realid(stationed_army()))); int _n = (vm)->sp; if (_n != 0) { _n--; (vm)->sp = _n; (vm)->stack[_n] = _v; } else { (vm)->throw_error(3); } } while (0); }
                    { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, k); }
                    game_script_vm->f4d09a0(reset_unit_modifiers_proc, LOM_GPAY(g_5a7cf8), -2);
                }
                if ((char)special_building_proc != 0) {
                    { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, (int)PF(this, short, 170)); }
                    { VmQ *vm = game_script_vm; do { ScriptValue _v; _v.tag = (1); lom_sv_put(_v, (lom_unit_realid(stationed_army()))); int _n = (vm)->sp; if (_n != 0) { _n--; (vm)->sp = _n; (vm)->stack[_n] = _v; } else { (vm)->throw_error(3); } } while (0); }
                    { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, k); }
                    { VmQ *vm = game_script_vm; ScriptValue t; t.tag = 1; t.i = 0; VM_PUSH_STRUCT(vm, t); }
                    game_script_vm->exec_value(special_building_proc, LOM_GPAY(g_5aa18c));
                }
            }
        }
        (*(int *)((char *)((lom_cld(8, &PF(this, int, 144)))) + ((off) + 0xc4 + (int)lom_slot_in((0xd0) - 0xc4)))) = 0;
        k++;
    } while (k < lom_unit_count(stationed_army()));
}
