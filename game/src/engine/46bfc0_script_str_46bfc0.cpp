#include "../../include/lom/unit.h"
#include <string.h>
#pragma intrinsic(strlen)
#include "../../include/lom/game/battle/combat_script.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/dragobj.h"
struct G3SEntB {
    int font_text_width(char *, int) __asm__("__ZN4G4CT15font_text_widthEPhi");
};
struct G3SResB {
    int graphic_width() __asm__("__ZN6G6ImpQ13graphic_widthEv");
};
struct G3SImpB {
    G3SResB *graphic_slot_at(int) __asm__("__ZN8G6ImpArr15graphic_slot_atEi");
    G3SEntB *f492de0(int) __asm__("__ZN8G6ImpArr7f492de0Ei");
};
extern G3SImpB imp_table;
struct G3SObjB {
    int script_str_46bfc0();
};
int G3SObjB::script_str_46bfc0()
{
    if (LOM_CTN(int, 0x34, 84) < 1)
        return 0;
    G3SResB *r = imp_table.graphic_slot_at(LOM_CTN(int, 0x28, 72));
    if (r == 0)
        return 0;
    G3SEntB *e = imp_table.f492de0(LOM_CTN(int, 8, 16));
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
            LOM_STRBITS val;
            if (vm->sp < PF(vm, int, 172)) {
                G3DSv *s = vm->stack;
                int n = vm->sp + 1;
                vm->sp = n;
                t = s[n - 1];
                tag = (char)t.tag;
                val = LOM_STRVAL(t);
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
            if (val != 0) {
                char *str = (char *)val;
                int len = strlen(str);
                int a = e->font_text_width(str, len);
                if (r->graphic_width() < a)
                    return e->font_text_width(str, len);
                return r->graphic_width();
            }
        }
    }
    return r->graphic_width();
}
