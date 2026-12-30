#define LOM_BIND_0 __asm__("__ZN7T47e99020follower_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN4Cls76vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN4Cls76vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN4Cls76vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN4Cls76vslot5Eiii")
#define LOM_BIND_7 __asm__("__ZN4Cls76vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN4Cls76vslot8EPv")
#define LOM_BIND_9 __asm__("__ZN4Cls76vslot9EPv")
#define LOM_BIND_10 __asm__("__ZN4Cls77vslot10El")
#define LOM_BIND_11 __asm__("__ZN4Cls77vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN4Cls77vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN7Holder67vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN7Holder67vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN7Holder67vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN4Cls77vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN4Cls77vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN7Holder67vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/types/battle_figure.h"

extern GameStateB9 g_5aa12c;
extern Cls4T spell_table;
extern int g_5cd2f0;
extern char *g_5cd2f4;
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
struct Cls7 : C7Q {
    virtual int vslot6(int a);
};
int Cls7::vslot6(int a)
{LOM_UNSHIFTED("src/eng/47d900_cls7_vslot6_47d900.cpp: view parted base: T:C7Q@src/eng/47d900_cls7_vslot6_47d900.cpp + 0x0 as T:Entity@src/eng/47d900_cls7_vslot6_47d900.cpp");
    char *d;
    PF(this, char, 104) |= 2;
    E7Army *e = (E7Army *)g_5aa12c.find(figure().f44, 0);
    if (e == 0)
        return 0;
    if (e->f420620())
        f4f5b30(PF(e, int, 2200));
    int tk = figure().f4c;
    if (tk >= 0 && tk < g_5cd2f0 && g_5cd2f4 != 0)
        d = g_5cd2f4 + ((lom_ix(tk * 1000) - 0) / 1000 * 1104 + 0);
    else
        d = 0;
    if (d == 0)
        return 0;
    if (figure().f78 < figure().f7c) {
        int sc = e->f4209e0(e->location);
        if (PF(this, char, 96) & 0x20) {
            int dv = figure().f5c;
            if (dv != 0)
                sc = sc * 100 / dv;
            if (sc < 0)
                sc = 0;
        }
        int t = (id + g_5af134) % (sc + 1) == 0;
        figure().f78 += t;
        if ((PF(d, unsigned, 40) & 0x100000) || t) {
            if (PF(this, S7Obj *, 88) != 0)
                PF(this, S7Obj *, 88)->imp_player_step_frame();
            ((P7Obj *)((char *)this + (216)))->f4b0960(a);
            if (PF(this, H7Obj *, 312) != 0)
                PF(this, H7Obj *, 312)->f49d880();
            ((Q7Obj *)((char *)this + (240)))->f42dbb0(a);
        }
        if (figure().f78 != figure().f7c) {
            on_place();
            return 1;
        }
    }
    unsigned fl = this->flags;
    int bx, di;
    if (fl & 2) {
        int dir;
        if (fl & 8) {
            dir = g_5aa7d0;
            if (e->owner != combat_attacker_player)
                dir = (dir - 4) & 7;
            lom_cst(8, &(PF(this, unsigned, 96)),  (fl & 0xfffffff7));
        } else if (fl & 4) {
            dir = figure().f74;
            if (net_tick & 0x400)
                dir -= 3;
            else
                dir += 3;
            dir &= 7;
        } else {
            dir = figure().f74 - 4;
            dir &= 7;
        }
        int l1 = location;
        bx = l1 % map_get()->lw + g_55b0d0[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5615824 + lom_ix(dir) * 4) - 5618268) / 4)] * 2;
        int l2 = location;
        di = l2 / map_get()->lw + g_55b0f0[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5615856 + lom_ix(dir) * 4) - 5618300) / 4)] * 2;
        if (bx < 0 || bx >= map_get()->lw || di < 0 || di >= map_get()->lh)
            goto kill;
    } else {
        int l = e->location;
        int w = g_5ae9c4;
        bx = l % w + figure().f64;
        di = l / w + figure().f68;
    }
    {
        int loc = g_5aa12c.map.loc_index(bx, di);
        if (loc == location) {
            if (this->flags & 0x20) {
                if (this->flags & 0x100) {
                    int c = PF(e, int, 136);
                    if (figure().f74 != c) {
                        f47d8a0(c);
                        goto settle;
                    }
                }
                Rec7 *r = spell_table.f4efe80(figure().f58);
                if (r == 0)
                    goto kill;
                r->f4f1710((char *)this, e->id);
                goto kill;
            }
        settle:
            if (PF(this, S7Obj *, 88) != 0)
                PF(this, S7Obj *, 88)->imp_player_step_frame();
            ((P7Obj *)((char *)this + (216)))->f4b0960(a);
            if (PF(this, H7Obj *, 312) != 0)
                PF(this, H7Obj *, 312)->f49d880();
            ((Q7Obj *)((char *)this + (240)))->f42dbb0(a);
            if (figure().f7c == 0) {
                S7Obj *o = PF(this, S7Obj *, 88);
                if (o == 0)
                    return 0;
                if (o->f4 == 2)
                    return 0;
                if (e->f420620())
                    return 0;
            }
            figure().f80 = ( lom_cld ( 8 , & location ));
            f4f5b30(2);
            ((P7Obj *)((char *)this + (216)))->mount_sprites_set_action(f47d680(2));
            f47d630(2);
            f4f5b70(PF(e, int, 136));
            int ar = PF(e, int, 136);
            figure().f74 = ar;
            ((P7Obj *)((char *)this + (216)))->mount_sprites_set_facing(ar);
            if (PF(this, H7Obj *, 312) != 0)
                PF(this, H7Obj *, 312)->imp_player_set_heading(figure().f74);
            if (PF(this, H7Obj *, 328) != 0)
                PF(this, H7Obj *, 328)->imp_player_set_heading(figure().f74);
            figure().f7c = 0;
            on_place();
            return 1;
        }
        int bestk = 0;
        int best_d = 9999;
        int best_loc = -1;
        for (int k = 0; k < 8; k++) {
            int n = g_5ae970[location * 8 + k];
            int dd;
            if (n == loc)
                dd = 0;
            else
                dd = g_5aa12c.map.chebyshev(n, loc);
            if (dd < best_d) {
                best_loc = n;
                best_d = dd;
                bestk = k;
            }
        }
        if (PF(this, char, 96) & 2) {
            int r = e->f420910(location, bestk);
            unsigned f = this->flags;
            if (r == 0) {
                f |= 4;
                lom_cst(8, &(PF(this, unsigned, 96)),  (f));
                figure().f74 = bestk;
                f4f5b30(2);
                ((P7Obj *)((char *)this + (216)))->mount_sprites_set_action(f47d680(2));
                f47d630(2);
                int c = ++figure().f84;
                if (c > 10)
                    goto kill;
                return 1;
            }
            f &= 0xfffffffb;
            lom_cst(8, &(PF(this, unsigned, 96)),  (f));
        }
        figure().f80 = best_loc;
        figure().f74 = bestk;
        g_5aeef4 = 1;
        g_5aa12c.map.move_entity(this, location, figure().f80);
        figure().f78 = 0;
        int l = location;
        int w = g_5ae9c4;
        int px = l % w;
        int py = l / w;
        int dr = figure().f74;
        float A[11], B[11];
        ((MapM7 *)&g_5aa12c.map)->f4a6600(A, g_55b0d0[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5615824 + lom_ix(dr) * 4) - 5618268) / 4)] + px, g_55b0f0[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5615856 + lom_ix(dr) * 4) - 5618300) / 4)] + py);
        ((MapM7 *)&g_5aa12c.map)->f4a6600(B, px, py);
        float dx = A[0] - B[0];
        float dy = A[1] - B[1];
        float dz = A[2] - B[2];
        float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
        f4f5b30(0);
        ((P7Obj *)((char *)this + (216)))->mount_sprites_set_action(f47d680(0));
        f47d630(0);
        f4f5b70(figure().f74);
        ((P7Obj *)((char *)this + ( 216 )))->mount_sprites_set_facing(figure().f74);
        if (PF(this, H7Obj *, 312) != 0)
            PF(this, H7Obj *, 312)->imp_player_set_heading(figure().f74);
        if (PF(this, H7Obj *, 328) != 0)
            PF(this, H7Obj *, 328)->imp_player_set_heading(figure().f74);
        int sp = e->f4209c0();
        int tk2 = (int)(sp * dist);
        figure().f7c = tk2;
        if (tk2 < 1)
            figure().f7c = 1;
        on_place();
        return 1;
    }
kill:
    g_5aa12c.fn_483be0(this);
    return 1;
}

__asm__(".weak_definition __ZTV4Cls7");
