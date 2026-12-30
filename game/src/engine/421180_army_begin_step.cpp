#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g7tr3b.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g9tmcall.h"
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
extern int local_player_record_index;
extern int g_555828[], g_555848[];
extern int g_5557e4, new_location_proc, g_5a7be8;
extern char *map_cells;
struct Ar421;
struct Rr421 {
    int state;
    char pad[0x3fc];
    void f52ff40(Ar421 *) __asm__("__ZN4D2Zk8sq_focusEP4D2Uf");
    int f52d160() __asm__("__ZN5G12Z57f52d160Ev");
};
extern Rr421 g_rec_5a7d90[];
extern GameScript *game_script_vm;
struct Mp421 {
    char p00[0x18];
    char lom_gap_0[8]; int *cells;
    char p1c[0x50];
    char lom_gap_1[76]; int w;
    void f4a6dd0(Ar421 *, int, int) __asm__("__ZN3Map11move_entityEP6Entityii");
    void f4a6600(float *, int, int) __asm__("__ZN4MapV9fn_4a6600EPfii");
    void f4a6700(float *, int, int, Ar421 *) __asm__("__ZN4MapW9fn_4a6700EPfiiPv");
};
struct __attribute__((aligned(8))) Ob421 {
    char p[0x53c];
    char lom_gap_0[852]; int f53c;
    int f540;
};
struct Gw421 {
    int f418f70(Ar421 *, int) __asm__("__ZN3GS414army_tu_418f70EP5ArmyXi");
    Ar421 *f485080(int, int) __asm__("__ZN9GameState11lookup_armyEii");
    Ob421 *f482ac0(int, int) __asm__("__ZN9GameState4findEii");
};
extern Gw421 g_5aa12c;
struct Ui421 { void f4ba8d0(Ar421 *) __asm__("__ZN4G8Ev7f4ba8d0El"); };
extern Ui421 g_5a9ddc;
struct Tq421 { void f40d770(GameScript *, int) __asm__("__ZN4Self2goEP3VmXi"); void f40e250(GameScript *, int) __asm__("__ZN4Self2goEPvi"); };
extern Tq421 g_5aeeb0, g_5aeec0;
struct Sb421 { void f4087b0(Ar421 *) __asm__("__lom_abi_7f2d9d214a"); };
struct Fl421 { int net_count_active_computers() __asm__("__ZN3G8N26net_count_active_computersEv"); };
extern Fl421 *network_session;
struct Sv421 { int f508f10(int) __asm__("__ZN4G11L15list_get_508f10Ei"); };
extern Sv421 terrain_types;
struct Ar421 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    char p04[0x18];
    char lom_gap_0[24]; int pos;
    char lom_gap_1[4]; char p20[8];
    char lom_gap_2[8]; int id;
    char lom_gap_3[4]; char p2c[4];
    char lom_gap_4[4]; int fl;
    char lom_gap_5[4]; char p34[0x10];
    char lom_gap_6[16]; int dir;
    char lom_gap_7[4]; int owner;
    char lom_gap_8[4]; char p4c[4];
    char lom_gap_9[4]; int cur;
    char lom_gap_10[4]; char p54[0x14];
    char lom_gap_11[12]; Sb421 sub68;
    Mp421 *map_get() __asm__("__ZN4G9Ct7map_getEv");
    void f4176d0(int) __asm__("__ZN7A4176d014army_tu_4176d0Ei");
    void f419520(int) __asm__("__ZN4Self14army_tu_419520Ei");
    void f5070d0() __asm__("__ZN7T5070d018army_helper_5070d0Ev");
    int f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    int f420560() __asm__("__ZN4Self14army_tu_420560Ev");
    int f420490() __asm__("__ZN4Self34army_visibility_for_current_playerEv");
    int f4209c0() __asm__("__ZN6ArmySl16army_slot_4209c0Ev");
    int f41ebb0(int) __asm__("__ZN5ArmyT24army_start_state_effectsEi");
    int f47d680(int) __asm__("__ZN4Cls712cls7_nonnullEPv");
    void f411b50(int) __asm__("__ZN5ArmyH14army_tu_411b50Ei");
    int army_is_prisoner() __asm__("__ZN5G8Ent16army_is_prisonerEv");
    void army_restore_from_prisoner() __asm__("__ZN5G8Ent26army_restore_from_prisonerEv");
    void f41ae90() __asm__("__ZN5ArmyZ14army_tu_41ae90Ev");
    void army_begin_step();
};
void Ar421::army_begin_step()
{
    int d = dir;
    int p = pos;
    int *cl = map_get()->cells;
    int tgt = cl[d + p * 8];
    if ((fl & 0x4000) != 0) {
        void *a = ((G9TmCall &)region_map).region_map_get_region(((G9TmCall &)region_map).region_map_id_at_cell(pos));
        void *b = ((G9TmCall &)region_map).region_map_get_region(((G9TmCall &)region_map).region_map_id_at_cell(tgt));
        if (a != b) {
            f4176d0(0);
            fl |= 0x1000;
            return;
        }
    }
    int ref = id;
    if (g_5aa12c.f418f70(this, tgt) != 0) {
        if (g_5aa12c.f485080(ref, 0x2f) == this) f419520(tgt);
        return;
    }
    map_get()->f4a6dd0(this, pos, tgt);
    g_5a9ddc.f4ba8d0(this);
    f5070d0();
    g_rec_5a7d90[local_player_record_index].f52ff40(this);
    if (f420580() == 0) {
        g_5aeeb0.f40d770(game_script_vm, id);
        g_5aeec0.f40e250(game_script_vm, id);
    } else {
        sub68.f4087b0(this);
    }
    int ep = pos;
    EF(int, 2192) = 0;
    int wx = ep % map_get()->w;
    int ep2 = pos;
    int wy = ep2 / map_get()->w;
    int nx = g_555828[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5593128 + lom_ix(dir) * 4) - 5595008) / 4)] + wx;
    int ny = g_555848[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5593160 + lom_ix(dir) * 4) - 5595040) / 4)] + wy;
    float buf[22];
    float *o1 = buf;
    float *o2 = buf + (12);
    if (f420580() == 0) {
        map_get()->f4a6600(o1, nx, ny);
        map_get()->f4a6600(o2, wx, wy);
    } else {
        map_get()->f4a6700(o1, nx, ny, this);
        map_get()->f4a6700(o2, wx, wy, this);
    }
    float X = o1[0] - o2[0];
    float Y = o1[1] - o2[1];
    float Z = o1[2] - o2[2];
    float L = (float)sqrt(X * X + Y * Y + Z * Z);
    f41ebb0(0);
    ((G7Tr3b *)((char *)this + (2224)))->mount_sprites_set_action(f47d680(0));
    f411b50(0);
    EF(int, 2200) = 0;
    int one = 1;
    int r = network_session ? network_session->net_count_active_computers() : one;
    if (r != one || f420560() == 0 || f420490() != 0) {
        int n = (int)((float)f4209c0() * L);
        EF(int, 2196) = n;
        if (n < one) EF(int, 2196) = one;
    } else {
        EF(int, 2196) = one;
    }
    if (army_is_prisoner() != 0 && f420580() == 0) {
        Ob421 *o = g_5aa12c.f482ac0(EF(int, 2368), 0);
        if (o == 0) {
            army_restore_from_prisoner();
            f4176d0(0);
            return;
        }
        EF(int, 2192) = o->f53c;
        EF(int, 2196) = o->f540;
    }
    float v = EF(float, 2352) + EF(float, 2356);
    fl |= 0x10;
    EF(float, 2356) = v;
    if (v < EF(float, 2344))
        EF(float, 2356) = EF(float, 2344);
    else if (v > EF(float, 2348))
        EF(float, 2356) = EF(float, 2348);
    if (EF(int, 2184) < 0) f41ae90();
    v1c();
    if (f420560() != 0 && (fl & 0x20) != 0 && owner == g_rec_5a7d90[local_player_record_index].state && id == g_rec_5a7d90[local_player_record_index].f52d160()) {
        int s = terrain_types.f508f10(*(short *)(map_cells + pos * 8));
        if (s != g_5557e4 && new_location_proc != 0) {
            game_script_vm->exec_checked(new_location_proc, LOM_GPAY(g_5a7be8), 0);
            g_5557e4 = s;
        }
    }
}
