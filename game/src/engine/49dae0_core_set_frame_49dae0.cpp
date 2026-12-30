#define LOM_VIEW_graphics_sprite_import_780 p -> i
#define LOM_VIEW_graphics_sprite_import_785 p -> i
#define LOM_VIEW_graphics_sprite_import_822 p -> i
#define LOM_VIEW_graphics_sprite_import_872 v . i
#define LOM_VIEW_graphics_sprite_import_907 s [ n ] . tag = t
#define LOM_VIEW_graphics_sprite_import_908 s [ n ] . i = p
#define LOM_VIEW_graphics_sprite_import_943 p -> i
#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/game/graphics/sprite_import.h"
#endif
struct L49dae0 {
    int *p;
    void *s(int);
    void *a(int, int, int *);
    unsigned short *g(int, int, int, int *);
};
struct S49dae0 {
    int f0, f4, f8, fc;
};
struct T49dae0 {
    int c0; char lom_gap_0[4]; int  c4; char lom_gap_1[4]; int  c8; char lom_gap_2[4]; int  cc; char lom_gap_3[4]; int  c10; char lom_gap_4[4]; int  c14; char lom_gap_5[4]; int  c18;
    unsigned short *c1c;
    int c20; char lom_gap_6[4]; int  c24; char lom_gap_7[4]; int  c28;
    char lom_gap_8[4]; char pad[0x3c - 0x2c];
    char lom_gap_9[16]; L49dae0 *l;
    int n();
    int d(int, int);
    int core_set_frame_49dae0(S49dae0 *src);
};
int T49dae0::core_set_frame_49dae0(S49dae0 *src)
{
#ifdef __LP64__
    G6Sw *s = (G6Sw *)this;
    G6Sw *from = (G6Sw *)src;
    G6Mp *m = (G6Mp *)s->sk.src;
    if (m != 0 && m->o != 0) {
        int k = s->imp_player_frame_count();
        s->a4 = from->a4;
        s->ac = from->ac;
        s->a8 = from->a8;
        if (s->ac >= 0 && s->ac < k) {
            int r = s->f49dcf0(s->a10, s->a14);
            s->a24 = LOM_P2I(m->imp_seq_get_record(s->a4));
            s->a20 = LOM_P2I(m->imp_seq_get_direction(s->a4, r, &s->a28));
            s->a1c = (G6Fr *)m->imp_seq_get_frame(s->a4, r, s->ac, &s->a28);
            return 1;
        }
    }
    s->a1c = 0;
    s->ac = 0;
    return 0;
#else
    if (l != 0 && l->p != 0) {
        int k = n();
        c4 = src->f4;
        cc = src->fc;
        c8 = src->f8;
        if (cc >= 0 && cc < k) {
            int r = d(c10, c14);
            c24 = LOM_P2I(l->s(c4));
            c20 = LOM_P2I(l->a(c4, r, &c28));
            c1c = l->g(c4, r, cc, &c28);
            return 1;
        }
    }
    c1c = 0;
    cc = 0;
    return 0;
#endif
}
