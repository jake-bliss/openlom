#define LOM_VIEW_map_map_engine_778 p -> i
#define LOM_VIEW_map_map_engine_783 p -> i
#define LOM_VIEW_map_map_engine_820 p -> i
#define LOM_VIEW_map_map_engine_870 v . i
#define LOM_VIEW_map_map_engine_905 s [ n ] . tag = t
#define LOM_VIEW_map_map_engine_906 s [ n ] . i = p
#define LOM_VIEW_map_map_engine_941 p -> i
#include "../../include/lom/unit.h"
#ifdef __LP64__
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/game/map/map_engine.h"
#endif
extern int local_player_record_index;
struct V4b0ab0 {
    int v;
    char p[0x3fc];
};
extern V4b0ab0 g_5a8078[];
int f4b0c60(int *, int *, int, lom_iptr, int) __asm__("__Z18army_helper_4b0c60PiS_ili");
struct T4b0ab0 {
    int f0; lom_iptr f4; int f8; lom_iptr fc; int f10; lom_iptr f14; int f18; char lom_gap_0[4]; int  f1c; char lom_gap_1[4]; int  f20; char lom_gap_2[4]; int  f24; int  f28; int  f2c;
    int mount_type_load_imp2();
};
int T4b0ab0::mount_type_load_imp2()
{
    int v = g_5a8078[local_player_record_index].v;
#ifdef __LP64__
    G7S12 *g = (G7S12 *)this;
    int r1 = f4b0c60(&g->a18, &g->a24, g->a0, g->a4, v);
    int r2 = f4b0c60(&g->a1c, &g->a28, g->a8, g->ac, v);
    int r3 = f4b0c60(&g->a20, &g->a2c, g->a10, g->a14, v);
#else
    int r1 = f4b0c60(&f18, &f24, f0, f4, v);
    int r2 = f4b0c60(&f1c, &f28, f8, fc, v);
    int r3 = f4b0c60(&f20, &f2c, f10, f14, v);
#endif
    return r2;
}
#else
extern int local_player_record_index;
struct V4b0ab0 {
    int v;
    char p[0x3fc];
};
extern V4b0ab0 g_5a8078[];
struct T4b0ab0 {
    int f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24, f28, f2c;
    int m(int *, int *, int, int, int);
    int mount_type_load_imp2();
};
int T4b0ab0::mount_type_load_imp2()
{
    int v = g_5a8078[local_player_record_index].v;
    int r1 = m(&f18, &f24, f0, f4, v);
    int r2 = m(&f1c, &f28, f8, fc, v);
    int r3 = m(&f20, &f2c, f10, f14, v);
    return r2;
}
#endif
