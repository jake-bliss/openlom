#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/sprite_unit.h"
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
struct Ob {
    int u(Ob *) __asm__("__ZN5ArmyH19army_can_merge_withEPS_");
    void del() __asm__("__ZN8G1CArmyC14army_exit_siteEv");
    void v(Ob *) __asm__("__ZN5ArmyW10army_mergeEPS_");
};
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#include "../../include/lom/types/c_g12sl.h"
#include "../../include/lom/types/c_g5cd2ec.h"
#define BH_ROW(g, n, off) lom_urow(g, n)
#define BH_F0C(g, n, off) (*lom_uword(lom_urow(g, n), 0xc))
#define BH_CNT(g) LOM_UCOUNT(g)
#define BH_AF(a, vc5, nat) PF(a, int, nat)
#else
#define BH_ROW(g, n, off) ((off) + 0xc4 + (g))
#define BH_F0C(g, n, off) PF(g, int, (off) + 0xd0)
#define BH_CNT(g) PF(g, int, 0x4c)
#define BH_AF(a, vc5, nat) PF(a, int, vc5)
#endif
struct Self {
    void building_holy_gateway_effect(int id);
};
void Self::building_holy_gateway_effect(int id)
{LOM_UNSHIFTED("src/vm/42a110_op_enumunitartifacts.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as T:G1DS7@src/eng/428a30_art_list_enum_unit_artifacts.cpp"); LOM_UNSHIFTED("src/vm/42a3a0_op_validcurrentartifact.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as A:__ZN7G1DSelf20art_list_find_by_keyEi:t"); LOM_UNSHIFTED("src/vm/42a450_op_enumallartifacts.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as T:G1DS10@src/eng/428ba0_art_list_enum_all.cpp"); LOM_UNSHIFTED("src/vm/42a5c0_op_enuminvisibleartifacts.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as T:G1DS9@src/eng/428b40_art_list_enum_invisible.cpp"); LOM_UNSHIFTED("src/vm/42a730_op_createartifact.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as T:G1DSelf#b2187ff6"); LOM_UNSHIFTED("src/vm/42a910_op_createartifactnow.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as T:G1DSelf#b2187ff6"); LOM_UNSHIFTED("src/vm/42ab20_op_wieldartifactifroom.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as A:__ZN7G1DSelf18art_list_can_wieldEPi:t"); LOM_UNSHIFTED("src/vm/42ab20_op_wieldartifactifroom.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as A:__ZN7G1DSelf20art_list_find_by_keyEi:t"); LOM_UNSHIFTED("src/vm/42ab20_op_wieldartifactifroom.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as T:G1DSelf#b2187ff6"); LOM_UNSHIFTED("src/vm/42ace0_op_destroyartifact.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as A:__ZN7G1DSelf20art_list_find_by_keyEi:t"); LOM_UNSHIFTED("src/vm/42ace0_op_destroyartifact.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as T:G1DSelf#b2187ff6"); LOM_UNSHIFTED("src/vm/42b0a0_op_destroyartifacttype.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as T:G1DS20@src/eng/42aec0_art_find_by_id_42aec0.cpp"); LOM_UNSHIFTED("src/vm/42b0a0_op_destroyartifacttype.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as T:G1DSelf#b2187ff6"); LOM_UNSHIFTED("src/vm/42b730_op_wieldartifact.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as A:__ZN7G1DSelf20art_list_find_by_keyEi:t"); LOM_UNSHIFTED("src/vm/42b8c0_op_unwieldartifact.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as A:__ZN7G1DSelf20art_list_find_by_keyEi:t"); LOM_UNSHIFTED("src/vm/42ba50_op_enumwieldedartifacts.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as T:G1DS8@src/eng/428ad0_art_list_enum_wielded.cpp"); LOM_UNSHIFTED("src/vm/4a16b0_op_removedeadunits.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as A:__ZN5G12Sl23unit_set_special_effectEii:t"); LOM_UNSHIFTED("src/vm/4d69d0_op_isfullstrength.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as A:__ZN5G12Sl23unit_set_special_effectEii:t"); LOM_UNSHIFTED("src/vm/4e7cd0_op_getunitlevel.cpp: view unknown step: V:__ZN4Self28building_holy_gateway_effectEi:g~25:56557@src/eng/448c70_building_holy_gateway_effect.cpp + 0x0 as T:Slot4c#fee65608");
    char *self = (char *)this;
    SpriteUnit *e = g_state.find_sprite(id, 1);
    int off = 0;
    unsigned mask = 0;
    id = 0;
    int r4;
    if (e == 0) {
        OutputDebugStringA("DoSpecialAffect_HolyGateway - pToBuilding=NULL\r\n");
        return;
    }
    char *g = (char *)PF(self, ArmyA *, 144);
    int tot = off;
    if (g != 0 && (r4 = 0, 0 < BH_CNT(g))) {
        do {
            #ifdef __LP64__
            int k = *lom_uword(lom_urow(g, r4), 0);
#else
            int k = PF(g, int, off + 0xc4);
#endif
            char *o;
            if (k < 0 || k >= g_5cd2ec.n || g_5cd2ec.d == 0)
                o = 0;
            else
                o = g_5cd2ec.d + ((lom_ix(k * 1000) - 0) / 1000 * 1104 + 0);
            if (o != 0) {
                int l8;
                ((G12Sl *)BH_ROW(g, r4, off))->unit_get_attr_total(0x2e, &l8);
                g = PF(self, char *, 144);
                if (l8 <= BH_F0C(g, r4, off)) {
                    mask |= 1 << (r4 & 31);
                    id++;
                }
            }
            r4++;
#ifndef __LP64__
            off += 0x4c;
#endif
            tot = id;
        } while (r4 < BH_CNT(g));
    }
    if (0 < tot) {
        Ob *t = PF(self, Ob *, 144);
        if (tot <= BH_CNT(t)) {
            if (tot < BH_CNT(t)) {
                int l4;
                if (((ArmyUnit *)t)->army_tu_414e50_2(~mask, &l4) == 0)
                    return;
                t = (Ob *)g_state.find_unit(l4, 0);
                if (t == 0)
                    return;
            } else {
                lom_cst(8, &(PF(self, int, 144)),  (0));
            }
            if (PF(e, Ob *, 176) == 0) {
                PF(e, Ob *, 176) = t;
                lom_cst(8, &(PF(t, int, 80)),  ((lom_cld(8, &PF(e, int, 80)))));
                (*(int *)((LOM_UNSHIFTED("src/eng/448c70_building_holy_gateway_effect.cpp:97: +: object of unknown layout"), (char *)(PF(e, char *, 176)) + (56)))) = (lom_cld(8, &PF(e, int, 56)));
            } else {
                if (PF(e, Ob *, 176)->u(t)) {
                    if (PF(t, unsigned, 96) & 0x1c00000)
                        t->del();
                    t->v(PF(e, Ob *, 176));
                    return;
                }
                PF(e, Ob *, 176)->del();
                PF(e, Ob *, 176) = t;
                lom_cst(8, &(PF(t, int, 80)),  ((lom_cld(8, &PF(e, int, 80)))));
                (*(int *)((LOM_UNSHIFTED("src/eng/448c70_building_holy_gateway_effect.cpp:108: +: object of unknown layout"), (char *)(PF(e, char *, 176)) + (56)))) = (lom_cld(8, &PF(e, int, 56)));
            }
            *(unsigned *)&(*(int *)((LOM_UNSHIFTED("src/eng/448c70_building_holy_gateway_effect.cpp:110: +: object of unknown layout"), (char *)(PF(e, char *, 176)) + (96)))) |= 0x1000000;
            *(unsigned *)&(*(int *)((LOM_UNSHIFTED("src/eng/448c70_building_holy_gateway_effect.cpp:111: +: object of unknown layout"), (char *)(PF(e, char *, 176)) + (96)))) &= 0x9fffffff;
        }
    }
}
