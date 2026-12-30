#define LOM_VIEW_graphics_sprite_import_780 p -> i
#define LOM_VIEW_graphics_sprite_import_785 p -> i
#define LOM_VIEW_graphics_sprite_import_822 p -> i
#define LOM_VIEW_graphics_sprite_import_872 v . i
#define LOM_VIEW_graphics_sprite_import_907 s [ n ] . tag = t
#define LOM_VIEW_graphics_sprite_import_908 s [ n ] . i = p
#define LOM_VIEW_graphics_sprite_import_943 p -> i
#include "../../include/lom/unit.h"
#ifdef __LP64__
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
#endif
struct L49dbe0 {
    int s(int);
    int a(int, int, int *);
    int g(int, int, int, int *);
};
struct T49dbe0 {
    int c0; char lom_gap_0[4]; int  c4; char lom_gap_1[4]; int  c8; char lom_gap_2[4]; int  cc; char lom_gap_3[4]; int  c10; char lom_gap_4[4]; int  c14; char lom_gap_5[4]; int  c18; char lom_gap_6[4]; int  c1c; char lom_gap_7[4]; int  c20; char lom_gap_8[4]; int  c24; char lom_gap_9[4]; int  c28;
    char lom_gap_10[4]; unsigned char c2c;
    char pad[0x3c - 0x2d];
    char lom_gap_11[16]; L49dbe0 *l;
    void ca();
    int d(int, int);
    void army_update_49dbe0();
};
void T49dbe0::army_update_49dbe0()
{
#ifdef __LP64__
    G6Sw *s = (G6Sw *)this;
    G6Mp *m = (G6Mp *)s->sk.src;
    if (m != 0) {
        s->imp_player_create_surface();
        m = (G6Mp *)s->sk.src;
        s->a24 = LOM_P2I(m->imp_seq_get_record(s->a4));
        s->a20 = LOM_P2I(m->imp_seq_get_direction(s->a4, s->f49dcf0(s->a10, s->a14), &s->a28));
        s->a1c = (G6Fr *)m->imp_seq_get_frame(s->a4, s->f49dcf0(s->a10, s->a14), s->ac, &s->a28);
        s->a2c |= 1;
    }
#else
    if (l != 0) {
        ca();
        c24 = l->s(c4);
        c20 = l->a(c4, d(c10, c14), &c28);
        c1c = l->g(c4, d(c10, c14), cc, &c28);
        c2c |= 1;
    }
#endif
}
