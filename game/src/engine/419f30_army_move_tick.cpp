#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g1dimp.h"
#include "../../include/lom/types/c_g6sw.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
extern "C" void lom_vmt_army(const void *, int, int, int);
#endif
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g11id.h"
#include "../../include/lom/types/sound_manager.h"
struct MvMap {
    char p00[0x18];
    char lom_gap_0[8]; int *nb;                                     
    int f4a4c30(int loc) __asm__("__ZN3Map10tile_flagsEi");
    int f531fb0(int loc, Entity *e) __asm__("__ZN4D2Bo9best_slotEjPc");
};
struct MvTab {
    Entity *f4fbe60(Entity *after, int z) __asm__("__ZN5G10Fl26entity_table_next_of_classEP5G10Fei");
    Entity *f4f6000(int id) __asm__("__ZN11EntityTable3getEi");
};
struct MvPath {
    int f427930(int i) __asm__("__ZN4Bits18path_pool_get_stepEi");
    int f4278d0(int i) __asm__("__ZN4Bits22path_pool_is_last_stepEi");
    void path_pool_release_path(int *i) __asm__("__ZN7G1CRuns22path_pool_release_pathEPi");
    int path_pool_next_step(int *i, int adv) __asm__("__ZN7G1CRuns19path_pool_next_stepEPii");
};
struct MvPl {
    void f4bb100(Entity *e) __asm__("__ZN7T4bb10018army_helper_4bb100El");
};
struct MvHold : G6Sw {
    void f49d880() __asm__("__Z19render_thunk_49d880v");
};
struct MvSpr {
    void f4b0960(int) __asm__("__ZN7T4b096018cls7_helper_4b0960Ei");
    void mount_sprites_set_action(int) __asm__("__ZN6G7Tr3b24mount_sprites_set_actionEj");
    void mount_sprites_set_facing(int) __asm__("__ZN6G7Tr3b24mount_sprites_set_facingEi");
};
struct MvBarter {
    int barter_is_active() __asm__("__ZN9G2aBarter16barter_is_activeEv");
};
struct MvTrack {
    long army_id_plus_1;
    char lom_gap_0[40]; int x; char lom_gap_1[4]; int y;
    char lom_gap_2[28]; int pending;
};
struct MvV {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void on_place();                     
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void set_state(int st, int z);       
};
extern SoundManager g_585408;
extern int g_5867a0;
extern unsigned char g_583100;
extern MvBarter g_584cd4;
extern int g_579350, g_579354;
extern int army_changed_proc, g_5a7bf8;
extern VmQ *game_script_vm;

struct ArmyMv : ArmyA {
    int army_move_tick(int arg);
    void f41ebb0(int) __asm__("__ZN5ArmyT24army_start_state_effectsEi");
    int f47d680(int) __asm__("__ZN4Cls712cls7_nonnullEPv");
    void f411b50(int) __asm__("__ZN5ArmyH14army_tu_411b50Ei");
    void f41d220(int) __asm__("__ZN4Self15army_set_facingEi");
    void f41efa0(int) __asm__("__ZN5Ent4114army_set_stateEi");
    void f4176d0(int) __asm__("__ZN7A4176d014army_tu_4176d0Ei");
    int f41b670() __asm__("__ZN5ArmyH14army_tu_41b670Ev");
    void f420b80(int loc, int flags, int a, int target, int b, int c) __asm__("__ZN5ArmyW20army_order_long_moveEiiiiii");
    MvMap *map_get() __asm__("__ZN4G9Ct7map_getEv");
    int f420560() __asm__("__ZN4Self14army_tu_420560Ev");
    int f4c2a10(int) __asm__("__ZN5G8Ent7f4c2a10Ei");
    int f4192c0() __asm__("__ZN5ArmyH22army_min_movement_leftEv");
    void f419360(int) __asm__("__ZN5ArmyH19army_spend_movementEi");
    int f419ba0(int loc) __asm__("__ZN5ArmyH14army_tu_419ba0Ei");
    void f419520(int loc) __asm__("__ZN4Self14army_tu_419520Ei");
    int f419640(int dir, int loc, int next) __asm__("__ZN5ArmyY21army_sidestep_blockerEiii");
    int f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    int f426d20() __asm__("__ZN5ArmyH18army_helper_426d20Ev");
    void f4f5b70(int) __asm__("__ZN6Holder1fEi$147de341");
    void f421180() __asm__("__ZN5Ar42115army_begin_stepEv");
};

#define MV_MAP g_state.map
#define MV_TAB (*(MvTab *)&g_state.map.table)
#define MV_PATH (*(MvPath *)((char *)&g_state + 0x4dd0))
#define MV_BUSY PF(&g_state, int, 0x4dc8)
#define MV_TRACK PF(&g_state, char *, 0xb8)

int ArmyMv::army_move_tick(int arg)
{LOM_UNSHIFTED("src/eng/419f30_army_move_tick.cpp: view unknown step: V:__ZN6ArmyMv14army_move_tickEi:t:55513@src/eng/419f30_army_move_tick.cpp + 0x0 as T:MvTrack@src/eng/419f30_army_move_tick.cpp");
    if (flags & 8) {
        if (((G11Id *)&slots[f50])->f521e30()) {
            if (PF(this, G6Sw *, 88) != 0)
                PF(this, G6Sw *, 88)->imp_player_step_frame();
            ((MvSpr *)((char *)this + (2224)))->f4b0960(arg);
            if (PF(this, MvHold *, 2320) != 0)
                PF(this, MvHold *, 2320)->f49d880();
            ((G1DImp *)((char *)this + (2248)))->cls7_helper_42dbb0(arg);
        }
        g_5867a0 = lom_cld(8, &(id));
        g_585408.sound_stop_owner_channels();
        if (EF(int, 2192) == EF(int, 2196))
            return 1;
    }
    if (flags & 0x40000000)
        flags &= ~0x40000000;
    if (EF(int, 2192) < EF(int, 2196)) {
        if (EF(int, 2200) != 8 && EF(int, 2200) != 9) {
            f41ebb0(0);
            ((MvSpr *)((char *)this + (2224)))->mount_sprites_set_action(f47d680(0));
            f411b50(0);
            EF(int, 2200) = 0;
        }
        EF(int, 2192)++;
        (*(int *)((char *)(&g_state) + (31508))) = 1;
#ifdef __LP64__
lom_dbg_tn("mvw", 2, 0, 0, 0);
    lom_dbg_tn("Zstep", lom_cld ( 8 , & ( id) ) , EF(int, 2192), EF(int, 2196), 0);
    lom_vmt_army(this, id, EF(int, 2192), EF(int, 2196));
#endif
        if (PF(this, G6Sw *, 88) != 0)
            PF(this, G6Sw *, 88)->imp_player_step_frame();
        ((MvSpr *)((char *)this + (2224)))->f4b0960(arg);
        if (PF(this, MvHold *, 2320) != 0)
            PF(this, MvHold *, 2320)->f49d880();
        ((G1DImp *)((char *)this + (2248)))->cls7_helper_42dbb0(arg);
        if (g_rec_5a8078[local_player_record_index].state == 8) {
            if (EF(int, 2192) == EF(int, 2196) && location == EF(int, 2204)) {
                f41d220(3);
                for (int o = 0; o < 0x1c0; o += 0x38) {
                    MvTrack *t = (MvTrack *)((*(char * *)((char *)(&g_state) + (312))) + ((lom_ix(o) - 0) / 56 * 96 + 0));
                    if (t->army_id_plus_1 == id + 1) {
                        if (location % g_state.map.cw == t->x && location / g_state.map.cw == t->y) {
                            f41efa0(3);
                        } else {
                            VmQ *vm = game_script_vm;
                            VM_PUSH_LOCALVAL(vm, 1, id);
                            game_script_vm->f4d05e0(g_579350, LOM_GPAY(g_579354));
                        }
                        ((MvTrack *)((*(char * *)((char *)(&g_state) + (312))) + ((lom_ix(o) - 0) / 56 * 96 + 0)))->pending = 0;
                    }
                }
                return 1;
            }
            for (int o = 0; o < 0x1c0; o += 0x38) {
                if (((MvTrack *)((*(char * *)((char *)(&g_state) + (312))) + ((lom_ix(o) - 0) / 56 * 96 + 0)))->army_id_plus_1 == id + 1)
                    ((MvTrack *)((*(char * *)((char *)(&g_state) + (312))) + ((lom_ix(o) - 0) / 56 * 96 + 0)))->pending = 1;
            }
        }
        if (EF(int, 2192) != EF(int, 2196)) {
            ((MvV *)this)->on_place();
            return 1;
        }
        if (flags & 8)
            return 1;
        if (location == EF(int, 2204)) {
            flags |= 0x2000;
            if (flags & 0x20000) {
                MvPl *p = (owner >= 0 && owner < 16) ? (MvPl *)&g_state.players[owner] : 0;
                if (p != 0)
                    p->f4bb100(this);
            }
            if ((flags & 0x200000) && !(flags & 2)) {
                int found = 0;
                for (Entity *e = MV_TAB.f4fbe60(0, 0); e != 0; e = MV_TAB.f4fbe60(e, 0)) {
                    if (e != this && e->owner == owner && (e->flags & 0x100000) &&
                        PF(e, int, 2204) == (*(int *)((char *)this + (2204)))) {
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    Entity *t = MV_TAB.f4f6000(EF(int, 2208));
                    if (t == 0)
                        f4176d0(0);
                    else if (f41b670())
                        f420b80(t->location, 0x10040, -1, EF(int, 2208), EF(int, 2212), 0);
                    else
                        flags |= 2;
                }
            }
            if (EF(int, 2200) == 0 || EF(int, 2200) == 1) {
                lom_cst(8, &(f24),  (2));
                ((MvV *)this)->set_state(2, -1);
                f41efa0(2);
            }
            return 1;
        }
    }
    if (EF(int, 2184) < 0) {
        flags &= ~0x10;
        return 0;
    }
    if (g_584cd4.barter_is_active())
        return 1;
    int dir = (*(MvPath *)((char *)&g_state + (31520))).f427930((*(int *)((char *)this + (2184))));
    int dst = map_get()->nb[dir + location * 8];
    if ((flags & 0x8000) && !(flags & 0x100000) && g_state.lookup_army(EF(int, 2208), 0x2f) == 0) {
        f4176d0(0);
        return 1;
    }
    if (location != dst) {
        if (f420560()) {
            map_get()->f4a4c30(dst);
            int need = f4c2a10(map_get()->f531fb0(dst, this));
            int have = f4192c0();
            if (have >= need)
                f419360(need);
            if (have < need) {
                g_5867a0 = lom_cld(8, &(id));
                if (!(flags & 0x40)) {
                    f4176d0(0);
                    flags |= 0x1000;
                } else {
                    flags |= 0x1000;
                    f41ebb0(2);
                    ((MvSpr *)((char *)this + (2224)))->mount_sprites_set_action(f47d680(2));
                    f411b50(2);
                }
                if (owner == g_5a7d90[local_player_record_index].f0 && (flags & 0x20))
                    game_script_vm->f4d09a0(army_changed_proc, LOM_GPAY(g_5a7bf8), 0);
                return 1;
            }
            int r = f419ba0(dst);
            if (r == 1) {
                f419520(dst);
                return 1;
            }
            if (r != 3) {
                if (r != 2)
                    goto moved;
                if ((*(MvPath *)((char *)&g_state + (31520))).f4278d0((*(int *)((char *)this + (2184)))) == 0) {
                    int nx = map_get()->nb[(*(MvPath *)((char *)&g_state + (31520))).f427930((*(int *)((char *)this + (2184))) + 1) + dst * 8];
                    if (f419ba0(nx) == 0) {
                        if (f419640(dir, dst, nx) == 1)
                            return 1;
                        goto moved;
                    }
                }
            }
            f419520(dst);
            f4176d0(0);
            return 1;
        }
        flags &= ~4;
        unsigned fw;
        if (g_583100 != 2 || (MV_MAP.get_flagword(&fw, dst), !(fw & 0x400000)) || PF(&g_state, char, 29569) != 7) {
            if (MV_MAP.loc_find_of_class(dst, 0) == 0)
                goto moved;
            if ((*(MvPath *)((char *)&g_state + (31520))).f4278d0((*(int *)((char *)this + (2184)))) == 0) {
                int nx = map_get()->nb[(*(MvPath *)((char *)&g_state + (31520))).f427930((*(int *)((char *)this + (2184))) + 1) + dst * 8];
                if (MV_MAP.loc_find_id_of_class(nx, 0) == -1) {
                    if (dst == EF(int, 2204)) {
                        f4176d0(0);
                        goto moved;
                    }
                    if (f419640(dir, dst, nx) == 1)
                        return 1;
                }
            }
        }
        f4176d0(0);
        flags |= 4;
        return 1;
    }
moved:
    (*(int *)((char *)(&g_state) + (31508))) = 1;
#ifdef __LP64__
lom_dbg_tn("mvw", 2, 0, 0, 0);
#endif
    if ((flags & 0x8000) && EF(int, 2208) > 0 && !f420580()) {
        Entity *t = g_state.lookup_army(EF(int, 2208), 0x2f);
        if (t != 0 && t->owner == owner && t != this) {
            if (EF(int, 2204) != t->location && !(flags & 0x100000) && !f426d20()) {
                EF(int, 2204) = lom_cld ( 8 , & ( t->location) ) ;
                if (EF(int, 2184) >= 0)
                    (*(MvPath *)((char *)&g_state + (31520))).path_pool_release_path(&(*(int *)((char *)this + (2184))));
                if (f41b670())
                    f420b80(t->location, flags & 0x3bc0c8, -1, EF(int, 2208), EF(int, 2212), 0);
                else
                    t->flags |= 2;
            }
        } else if (MV_TAB.f4f6000(EF(int, 2208)) == 0) {
            EF(int, 2208) = -1;
        }
    }
    int f = (*(MvPath *)((char *)&g_state + (31520))).path_pool_next_step(&(*(int *)((char *)this + (2184))), 1);
    if (f >= 8)
        return 1;
    f4f5b70(f);
    lom_cst(8, &((*(int *)((char *)this + (136)))),  (f));
    ((MvSpr *)((char *)this + (2224)))->mount_sprites_set_facing(f);
    if (PF(this, MvHold *, 2320) != 0)
        PF(this, MvHold *, 2320)->imp_player_set_heading(f);
    if (PF(this, MvHold *, 2336) != 0)
        PF(this, MvHold *, 2336)->imp_player_set_heading(EF(int, 136));
    f421180();
    return 1;
}
