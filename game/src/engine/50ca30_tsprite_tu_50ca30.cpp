#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/terrain_sprite.h"
#ifdef __LP64__
#include "../../include/lom/lp64.h"
extern short combat_proc_id;
extern int g_5cca70, g_5cca74, current_combat_terrain_sprite_type, combat_terrain_sprite_proc_id, g_5ccab8, g_5cd1f0;
extern short g_5cd1ac;
extern unsigned short g_5cd198;
struct E12 {
    short a, pad;
    int b, c;
};
extern GameState g_5aa12c;
struct Rec {
    void c() __asm__("__ZN4G9Bx7f4ecc90Ev");
};
extern Rec g_5cca70r;
#ifdef __LP64__
struct Bx2 { lom_iptr a0, a4; };
#endif
struct Self : TerrainSprite {
    void s5c5d0() __asm__("__ZN4Self22tsprite_run_setup_procEv");
    int s5c7f0() __asm__("__ZN1T17tsprite_all_readyEv");
    lom_uptr s5c500() __asm__("__ZN4Self22tsprite_query_map_fileEv");
    lom_uptr s5c430() __asm__("__ZN4Self26tsprite_query_tileset_nameEv");
    void tsprite_tu_50ca30(int z);
};
void Self::tsprite_tu_50ca30(int z)
{LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as V:__ZN4Self17tsprite_tu_50ca30Ei:self:51764@src/eng/50ca30_tsprite_tu_50ca30.cpp");
    TerrainSprite *self = this;
    int sel = -1;
    int sv = self->f54;
    if (z != 0 && lom_cld(8, &(PF(self, int, 176))) == 0) {
        int i = 0;
        int cnt = self->f4e;
        if (0 < cnt) {
            int *p = (int *)((LOM_UNSHIFTED("src/eng/50ca30_tsprite_tu_50ca30.cpp:40: +: access through a polymorphic slot"), PF(self, char *, 160) + 8));
            do {
                if (lom_cld(8, p) != 0) {
#ifdef __LP64__
                    self->f54 = (LOM_UNSHIFTED("src/eng/50ca30_tsprite_tu_50ca30.cpp:44: rd: access through a polymorphic slot"), (*(int *)((LOM_UNSHIFTED("src/eng/50ca30_tsprite_tu_50ca30.cpp:44: +: access through a polymorphic slot"), (char *)(PF(self, char *, 160)) + (i * 16)))));
#else
                    PF(self, int, 0x54) = PF(PF(self, char *, 0x50), int, i * 0xc);
#endif
                    sel = i;
                    break;
                }
                i++;
#ifdef __LP64__
                p += 4;
#else
                p += 3;
#endif
            } while (i < cnt);
        }
    }
    combat_proc_id = (short)self->f54;
    s5c5d0();
    if (s5c7f0() != 0)
        g_5cca70r.c();
#ifdef __LP64__
    ((Bx2 *)&g_5cca70r)->a0 = s5c500();
    ((Bx2 *)&g_5cca70r)->a4 = s5c430();
#else
    g_5cca70 = s5c500();
    g_5cca74 = s5c430();
#endif
    current_combat_terrain_sprite_type = ( lom_cld ( 8 , & self->f48 ));
    combat_terrain_sprite_proc_id = self->f54;
    g_5aa12c.clear_pairs_488640();
    g_5cd1ac = (short)self->f54;
    int i = 0;
    g_5cd198 = (unsigned short)((self->flags >> 8) & 1);
    if (0 < (int)self->f4e) {
        E12 *arr = PF(self, E12 *, 160);
        do {
#ifdef __LP64__
            E12 *el = (E12 *)((char *)arr + i * 16);
            int yy = el->b;
            g_5aa12c.set_pair_488660_2(el->a, (short)yy);
#else
            int yy = arr[i].b;
            g_5aa12c.set_pair_488660_2(arr[i].a, (short)yy);
#endif
            i++;
        } while (i < (int)self->f4e);
    }
    g_5cd1f0 = 0;
    g_5ccab8 = sel;
    self->f54 = sv;
}
#else
extern short combat_proc_id;
extern int g_5cca70, g_5cca74, current_combat_terrain_sprite_type, combat_terrain_sprite_proc_id, g_5ccab8, g_5cd1f0;
extern short g_5cd1ac;
extern unsigned short g_5cd198;
struct E12 {
    short a, pad;
    int b, c;
};
struct GS {
    void a();
    void b(short, short);
};
extern GS g_5aa12c;
struct Rec {
    void c();
};
extern Rec g_5cca70r;
struct Self {
    void s5c5d0();
    int s5c7f0();
    int s5c500();
    int s5c430();
    void tsprite_tu_50ca30(int z);
};
void Self::tsprite_tu_50ca30(int z)
{
    char *self = (char *)this;
    int sel = -1;
    int sv = PF(self, int, 0x54);
    if (z != 0 && PF(self, int, 0x58) == 0) {
        int i = 0;
        int cnt = PF(self, short, 0x4e);
        if (0 < cnt) {
            int *p = (int *)(PF(self, char *, 0x50) + 8);
            do {
                if (*p != 0) {
                    PF(self, int, 0x54) = PF(PF(self, char *, 0x50), int, i * 0xc);
                    sel = i;
                    break;
                }
                i++;
                p += 3;
            } while (i < cnt);
        }
    }
    combat_proc_id = (short)PF(self, int, 0x54);
    s5c5d0();
    if (s5c7f0() != 0)
        g_5cca70r.c();
    g_5cca70 = s5c500();
    g_5cca74 = s5c430();
    current_combat_terrain_sprite_type = PF(self, int, 0x48);
    combat_terrain_sprite_proc_id = PF(self, int, 0x54);
    g_5aa12c.a();
    g_5cd1ac = (short)PF(self, int, 0x54);
    int i = 0;
    g_5cd198 = (unsigned short)((PF(self, unsigned, 0x30) >> 8) & 1);
    if (0 < (int)PF(self, short, 0x4e)) {
        E12 *arr = PF(self, E12 *, 0x50);
        do {
            int yy = arr[i].b;
            g_5aa12c.b(arr[i].a, (short)yy);
            i++;
        } while (i < (int)PF(self, short, 0x4e));
    }
    g_5cd1f0 = 0;
    g_5ccab8 = sel;
    PF(self, int, 0x54) = sv;
}
#endif
