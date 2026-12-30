#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern GameScript *game_script_vm;
extern GameState g_5aa12c;
struct VM2 {
    void run(unsigned, int *) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#include "../../include/lom/types/c_g12sl.h"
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
    void bldg_helper_448870();
};
void Self::bldg_helper_448870()
{LOM_UNSHIFTED("src/eng/4473e0_bldg_tu_4473e0.cpp: view parted type: V:__ZN4Self18bldg_helper_448870Ev:self:52448@src/eng/448870_bldg_helper_448870.cpp + 0x0 as T:Entity@src/eng/4473e0_bldg_tu_4473e0.cpp"); LOM_UNSHIFTED("src/eng/4476c0_bldg_tu_4476c0.cpp: view parted type: V:__ZN4Self18bldg_helper_448870Ev:self:52448@src/eng/448870_bldg_helper_448870.cpp + 0x0 as T:Entity@src/eng/4476c0_bldg_tu_4476c0.cpp"); LOM_UNSHIFTED("src/eng/449b10_net_handle_do_special_building.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as V:__ZN4Self18bldg_helper_448870Ev:self:52448@src/eng/448870_bldg_helper_448870.cpp");
    char *self = (char *)this;
    char *g = PF(self, char *, 144);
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
            if (o != 0 && PF(o, int, 56) == 4 && ((G12Sl *)BH_ROW(g, n, off))->unit_get_special_effect(4) == 0 && PF(&g_5aa12c, char, 144) != 0) {
                ((G12Sl *)BH_ROW(PF(self, char *, 144), n, off))->unit_set_special_effect(4, 1);
                { GameScript *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, (int)PF(self, short, 170)); }
                { GameScript *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, BH_ID(PF(self, char *, 144))); }
                { GameScript *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, n); }
                { GameScript *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, 0); }
                ((VM2 *)game_script_vm)->run(g_5aa12c.f5c, g_5aa12c.f60);
            }
            BH_F0C(PF(self, char *, 144), n, off) = 0;
            g = PF(self, char *, 144);
            n++;
#ifndef __LP64__
            off += 0x4c;
#endif
        } while (n < BH_CNT(g));
    }
}
