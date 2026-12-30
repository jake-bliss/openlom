#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_script.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/dragobj.h"
struct __attribute__((aligned(8))) G3SEnt {
    char p[8];
    char lom_gap_0[4]; int off;
};
struct G3SRes {
    int graphic_height() __asm__("__ZN6G6ImpQ14graphic_heightEv");
};
struct G3SImp {
    G3SRes *graphic_slot_at(int) __asm__("__ZN8G6ImpArr15graphic_slot_atEi");
    G3SEnt *f492de0(int) __asm__("__ZN8G6ImpArr7f492de0Ei");
};
extern G3SImp imp_table;
struct G3SObj {
    int script_val_46c1f0();
};
int G3SObj::script_val_46c1f0()
{
    if (LOM_CTN(int, 0x34, 84) < 1)
        return 0;
    G3SRes *r = imp_table.graphic_slot_at(LOM_CTN(int, 0x28, 72));
    if (r == 0)
        return 0;
    G3SEnt *e = imp_table.f492de0(LOM_CTN(int, 8, 16));
    if (e != 0) {
        G3DSv t;
        t.i = ( lom_cld ( 8 , & LOM_CTNW(int, 0x24, 64)) ) ;
        unsigned fl = LOM_CTN(unsigned, 0x20, 56);
        if ((char)fl == 6 && (fl & 0x100) == 0) {
            g3d_push1(game_script_vm, LOM_CTN(int, 0x2c, 76));
            g3d_push1(game_script_vm, LOM_CTN(int, 0x30, 80));
            g3d_push1(game_script_vm, LOM_CTN(int, 0x34, 84));
            game_script_vm->f4d05e0(LOM_CTN(unsigned, 0x20, 56), LOM_CTN_PROC24);
            G3DVm *vm = game_script_vm;
            char tag;
            int val;
            if (vm->sp < PF(vm, int, 172)) {
                G3DSv *s = vm->stack;
                int n = vm->sp + 1;
                vm->sp = n;
                t = s[n - 1];
                tag = (char)t.tag;
                val = t.i;
            } else {
                vm->err = 6;
                vm->f4d4550();
                tag = 0;
                vm->err = 0;
                val = t.i;
                vm->aux = 0;
            }
            int er = vm->err;
            vm->err = 0;
            vm->aux = 0;
            if (er == 0) {
                if (tag != 8) {
                    vm->err = 0xe;
                    vm->f4d4550();
                    vm->err = 0;
                    vm->aux = 0;
                    val = 0;
                }
            } else
                val = 0;
            if (val != 0)
                return r->graphic_height() + e->off;
        }
    }
    return r->graphic_height();
}
