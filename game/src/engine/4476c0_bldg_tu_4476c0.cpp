#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/types/eng_unit.h"
extern char player_table[];
extern GameStateB9 g_5aa12c;
extern VmQ *game_script_vm;
extern int special_building_proc;
extern int g_5cd2f0;
extern char *g_5cd2f4;
void BldB9::f4476c0()
{LOM_UNSHIFTED("src/eng/4476c0_bldg_tu_4476c0.cpp: view parted base: T:BldB9@src/eng/4476c0_bldg_tu_4476c0.cpp + 0x0 as T:Entity@src/eng/4476c0_bldg_tu_4476c0.cpp");
    int c, sel, a, b;
    int k, off;
    EntR *te;
    char *pl, *q;
    if (lom_cld(8, &(owner)) == 0)
        return;
    if (((OwnQ *)lom_cld(8, &(owner)))->army_has_prisoners() == 0)
        return;
    b = -1;
    a = -1;
    c = 0;
    k = 0;
    off = LOM_UOFF0;
    if (LOM_UCOUNT(lom_cld ( 8 , & ( owner ) )) > 0) {
        do {
            SlotQ *s0 = (SlotQ *)(lom_cld(8, &(owner)) + off + 0xc4);
            int id = *(int *)s0;
            char *e;
            if (id >= 0 && id < g_5cd2f0 && g_5cd2f4 != 0)
                e = g_5cd2f4 + ((lom_ix(id * 1000) - 0) / 1000 * 1104 + 0);
            else
                e = 0;
            if (e != 0 && PF(e, int, 56) == 1 && s0->f529180() != 0) {
                c++;
                sel = k;
                if (((SlotQ *)( ( lom_cld ( 8 , &PF(this, int, 144 ) )) + off + 0xc4))->unit_get_special_effect(1) != 0) {
                    if (a != -1) {
                        if ((*(int *)((char *)((lom_cld(8, &PF(this, int, 144)))) + ((off) + 0xc4 + (int)lom_slot_in((0xd4) - 0xc4)))) > (*lom_uword(lom_urow((char *)((lom_cld(8, &PF(this, int, 144)))), (a)), (0x10))))
                            a = k;
                    } else
                        a = k;
                } else {
                    if (b == -1 || (*(int *)((char *)((lom_cld(8, &PF(this, int, 144)))) + ((off) + 0xc4 + (int)lom_slot_in((0xd4) - 0xc4)))) > (*lom_uword(lom_urow((char *)((lom_cld(8, &PF(this, int, 144)))), (b)), (0x10))))
                        b = k;
                }
            }
            (*(int *)((char *)((lom_cld(8, &PF(this, int, 144)))) + ((off) + 0xc4 + (int)lom_slot_in((0xd0) - 0xc4)))) = 0;
            k++;
            off += LOM_ROWSTEP;
        } while (k < lom_unit_count(stationed_army()));
    }
    if (c != 1) {
        if (b != -1)
            sel = b;
        else
            sel = a;
    }
    te = (EntR *)g_5aa12c.find((*(int *)((char *)((lom_cld(8, &PF(this, int, 144)))) + (((2376) + 0 * (int)sizeof(char))))), 0);
    if (te == 0)
        return;
    (*(int *)((char *)((lom_cld(8, &PF(this, int, 144)))) + ((lom_uslot_off(sel) + lom_slot_in((0xd4) - 0xc4))))) += 0x3e800;
    if ((char)special_building_proc != 0) {
        { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, (int)PF(this, short, 170)); }
        { VmQ *vm = game_script_vm; do { ScriptValue _v; _v.tag = (1); lom_sv_put(_v, (lom_unit_realid(stationed_army()))); int _n = (vm)->sp; if (_n != 0) { _n--; (vm)->sp = _n; (vm)->stack[_n] = _v; } else { (vm)->throw_error(3); } } while (0); }
        { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, sel); }
        int r = te->f522870();
        { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, r); }
        game_script_vm->exec_value(special_building_proc, LOM_GPAY(g_5aa18c));
    }
    ((SlotQ *)(((char *)((lom_cld(8, &PF(this, int, 144)))) + lom_uslot_off(sel))))->unit_set_special_effect(1, 1);
    {
        int pi = ((EngUnit *)te)->orig_owner;
        if (pi >= 0 && pi < 16)
            pl = (char *)&player_table + pi * LOM_PLSTRIDE;
        else
            pl = 0;
    }
    if (pl != 0) {
        int qi = (*(int *)((char *)((lom_cld(8, &PF(this, int, 144)))) + (((144) + 0 * (int)sizeof(char)))));
        if (qi >= 0 && qi < 16)
            q = pl + qi * LOM_HSTRIDE + LOM_SZ(0xd28, 3440);
        else
            q = 0;
        if (q != 0) {
            if (PF(q, int, LOM_SZ(0xc, 12)) > 0x50)
                PF(q, int, LOM_SZ(0xc, 12)) = 0x50;
            { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, ((EngUnit *)te)->orig_owner); }
            { VmQ *vm = game_script_vm; do { ScriptValue _v; _v.tag = (1); lom_sv_put(_v, ((*(int *)((char *)((lom_cld(8, &PF(this, int, 144)))) + (((144) + 0 * (int)sizeof(char))))))); int _n = (vm)->sp; if (_n != 0) { _n--; (vm)->sp = _n; (vm)->stack[_n] = _v; } else { (vm)->throw_error(3); } } while (0); }
            { VmQ *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, 0); }
            game_script_vm->f4d09a0(political_attitude_change_proc, LOM_GPAY(political_attitude_change_proc_value), -3);
        }
    }
    te->army_restore_from_prisoner();
    te->f41e170(-1);
}
