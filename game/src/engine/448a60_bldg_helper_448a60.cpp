#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern GameScript *game_script_vm;
extern unsigned reset_unit_modifiers_proc;
extern int *g_5a7cf8;
struct VM2 {
    void run(unsigned, int *, int) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
};
struct Obj {
    void f(int) __asm__("__ZN4Army12army_set_f14Ei");
};
struct Slot {
    int q(int) __asm__("__ZN5G12Sl23unit_get_special_effectEi");
    void s(int, int) __asm__("__ZN5G12Sl23unit_set_special_effectEii");
    void a(int, int *) __asm__("__ZN5G12Sl19unit_get_attr_totalElPi");
    void b(int *, int *) __asm__("__ZN5G11Sq27unit_get_hit_points_and_maxEPiS0_");
    int c(int) __asm__("__ZN4D2Sy13sl_distributeEi");
    Obj *d() __asm__("__ZN5G12Sl7f529180Ev");
};
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#include "../../include/lom/types/c_g5cd2ec.h"
#define BH_ROW(g, n, off) lom_urow(g, n)
#define BH_F0C(g, n, off) (*lom_uword(lom_urow(g, n), 0xc))
#define BH_CNT(g) LOM_UCOUNT(g)
#define BH_ID(a) LOM_UREALID(a)
#else
#define BH_ROW(g, n, off) ((off) + 0xc4 + (g))
#define BH_F0C(g, n, off) PF(g, int, (off) + 0xd0)
#define BH_CNT(g) PF(g, int, 0x4c)
#define BH_ID(a) PF(a, int, 0x28)
#endif
struct Self {
    void bldg_helper_448a60();
};
void Self::bldg_helper_448a60()
{
    char *self = (char *)this;
    char *g = (char *)PF(self, ArmyA *, 144);
    int n;
    if (g != 0 && (n = 0, 0 < BH_CNT(g))) {
        int off = 0;
        do {
            #ifdef __LP64__
            int k = *lom_uword(lom_urow(g, n), 0);
#else
            int k = PF(g, int, off + 0xc4);
#endif
            char *o;
            if (k < 0 || k >= g_5cd2ec.n || g_5cd2ec.d == 0)
                o = 0;
            else
                o = g_5cd2ec.d + ((lom_ix(k * 1000) - 0) / 1000 * 1104 + 0);
            if (o != 0 && PF(o, int, 56) == 5 && ((Slot *)BH_ROW(g, n, off))->q(5) == 0) {
                int lc = 0;
                Slot *sl = (Slot *)BH_ROW(PF(self, char *, 144), n, off);
                sl->a(0x2e, &lc);
                BH_F0C(PF(self, char *, 144), n, off) = lc;
                int l4, l8;
                ((Slot *)BH_ROW(PF(self, char *, 144), n, off))->b(&l4, &l8);
                if (0 < l8 - l4 && ((Slot *)BH_ROW(PF(self, char *, 144), n, off))->c(l8 - l4)) {
                    { GameScript *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, BH_ID(PF(self, char *, 144))); }
                    { GameScript *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, n); }
                    ((VM2 *)game_script_vm)->run(reset_unit_modifiers_proc, g_5a7cf8, -2);
                }
                Obj *ob = ((Slot *)BH_ROW(PF(self, char *, 144), n, off))->d();
                if (ob != 0) {
                    int l14 = 0;
                    ((Slot *)BH_ROW(PF(self, char *, 144), n, off))->a(0x48, &l14);
                    if (l14 < 0)
                        l14 = 0;
                    ob->f(l14);
                }
                ((Slot *)BH_ROW(PF(self, char *, 144), n, off))->s(5, 1);
            }
            g = PF(self, char *, 144);
            n++;
#ifndef __LP64__
            off += 0x4c;
#endif
        } while (n < BH_CNT(g));
    }
}
