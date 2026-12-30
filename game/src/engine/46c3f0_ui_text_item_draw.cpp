#include "../../include/lom/unit.h"
#include <string.h>
#pragma intrinsic(strlen)
#include "../../include/lom/game/battle/combat_script.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/dragobj.h"
#include "../../include/lom/types/res_mgr.h"
struct __attribute__((aligned(8))) G3TE {
    char p[8];
    char lom_gap_0[4]; int off;
    int font_text_width(char *, int) __asm__("__ZN4G4CT15font_text_widthEPhi");
    void f47f0a0(int *, char *, int, int, int, int, int) __asm__("__ZN6D1Font14font_draw_textEP5D1DstPhiiiii");
};
struct G3TR {
    int graphic_width() __asm__("__ZN6G6ImpQ13graphic_widthEv");
    int graphic_height() __asm__("__ZN6G6ImpQ14graphic_heightEv");
    int graphic_bounds(int *, int, int) __asm__("__ZN5G6Imp14graphic_boundsEP6G5Rectii");
    void graphic_draw(int *, int, int, int, int) __asm__("__ZN5G6Imp12graphic_drawEP4G6Pliiii");
};
struct G3TI {
    G3TR *graphic_slot_at(int) __asm__("__ZN8G6ImpArr15graphic_slot_atEi");
    G3TE *f492de0(int) __asm__("__ZN8G6ImpArr7f492de0Ei");
};
extern G3TI imp_table;
extern ResMgr g_584ae8;
struct G3TObj {
    void ui_text_item_draw(int *p1, int x, int y);
};
void G3TObj::ui_text_item_draw(int *p1, int x, int y)
{
    volatile int room[1];
    room[0] = 0;
    if (LOM_CTN(int, 0x34, 84) > 0) {
        G3TR *r = imp_table.graphic_slot_at(LOM_CTN(int, 0x28, 72));
        if (r != 0) {
            char *str = 0;
            int sh = 0, ls = 0, off = 0;
            int w = r->graphic_width();
            int len;
            G3TE *e = imp_table.f492de0(LOM_CTN(int, 8, 16));
            if (e != 0) {
                char *s = LOM_CTN_STR24;
                unsigned fl = LOM_CTN(unsigned, 0x20, 56);
                if ((char)fl == 6 && (fl & 0x100) == 0) {
                    g3d_push1(game_script_vm, LOM_CTN(int, 0x2c, 76));
                    g3d_push1(game_script_vm, LOM_CTN(int, 0x30, 80));
                    g3d_push1(game_script_vm, LOM_CTN(int, 0x34, 84));
                    game_script_vm->f4d05e0(LOM_CTN(unsigned, 0x20, 56), LOM_CTN_PROC24);
                    G3DVm *vm = game_script_vm;
                    char tag;
                    if (vm->sp < PF(vm, int, 172)) {
                        G3DSv *sv = vm->stack;
                        int n = vm->sp + 1;
                        vm->sp = n;
                        tag = (char)sv[n - 1].tag;
                        s = (char *)LOM_STRVAL(sv[n - 1]);
                    } else {
                        vm->err = 6;
                        vm->f4d4550();
                        tag = 0;
                        vm->err = 0;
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
                            s = 0;
                        }
                    } else
                        s = 0;
                    str = s;
                    if (s != 0) {
                        len = strlen(s);
                        int a = e->font_text_width(s, len);
                        if (w <= a)
                            w = a;
                        int d = (r->graphic_width() - a) >> 1;
                        if (d < 0) {
                            sh = -d;
                            d = ls;
                        }
                        ls = d;
                        off = e->off;
                    }
                }
            }
            struct { int a, b, c, d; } o;
            if (r->graphic_bounds(&o.a, sh + x, y) == 0) {
                o.a = 0;
                o.b = 0;
            } else {
                o.a = sh + x - o.a;
                o.b = y - o.b;
            }
            r->graphic_draw(p1, o.a + sh + x, o.b + y, -1, 1);
            if (str != 0) {
                e->f47f0a0(p1, str, ls + x, r->graphic_height() + y, len, 0, -1);
            }
            int h2 = r->graphic_height();
            g_584ae8.clip_500650(x, y, w - 1 + x, h2 + off - 1 + y);
        }
    }
}
