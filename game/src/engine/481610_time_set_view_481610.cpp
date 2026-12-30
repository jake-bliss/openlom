#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/save_load.h"
extern int map_grid_width;
extern int map_view_mode, g_557308, g_55c998, g_5a7b4c;
extern char g_5a7ae4[];
extern char g_5a7ae8[];
struct E2Rm {
    int f481590(int i) __asm__("__ZN5G5Gs325line_of_sight_setting_getEi");
};
struct E2Mp {
    int f4a61e0(int a, int b) __asm__("__lom_abi_c657faba73");
};
struct E2Vw {
    void f469fd0(int a) __asm__("__ZN5G3DCV19light_set_color_allEi");
    void f518580(int a) __asm__("__ZN5G11Sv21map_view_set_wrappingEi");
    void f519b30(int a) __asm__("__ZN4E4Lt35map_view_project_and_light_verticesEi");
    void f51ab30(int x, int y, int w, int h) __asm__("__ZN7E4GBase3v10Eiiii");
};
struct E2Gs481610 : GameState {
    void time_set_view(int p);
};
#define E2VW ((E2Vw *)((char *)&g_584ae8 + 0x2be8))
void E2Gs481610::time_set_view(int p)
{
    *(int *)((char *)this + (2556)) = p;
    *(int *)((char *)this + (29624)) = ((E2Rm *)&g_res)->f481590(p);
    g_state.time_set_tick_481a10(*(int *)(g_5a7ae4 + p * 12));
    int w = *(int *)((char *)this + (29784));
    int h = *(int *)((char *)this + (29792));
    int c;
    if (w > 0)
        c = ((E2Mp *)((char *)this + (29616)))->f4a61e0(0x140, 0xc0);
    else
        c = -1;
    int ok = 1;
    int tx, ty;
    if (c < 0) {
        tx = w >> 1;
        ty = h >> 1;
    } else {
        ty = c / map_grid_width;
        tx = c % map_grid_width;
    }
    ((E2Vw *)((char *)&g_584ae8 + (12000)))->f469fd0((p == 3 && g_583100 == 2) ? g_5a7b4c : *(int *)(g_5a7ae8 + p * 12));
    switch (*(int *)((char *)this + (2556))) {
    case 2:
        map_view_mode = 2;
        g_557308 = 1;
        g_55c998 = 1;
        ((E2Vw *)((char *)&g_584ae8 + (12000)))->f518580(1);
        break;
    case 5:
        g_557308 = 2;
        map_view_mode = 1;
        g_55c998 = 1;
        ((E2Vw *)((char *)&g_584ae8 + (12000)))->f518580(1);
        break;
    case 6:
        map_view_mode = 3;
        g_557308 = 2;
        g_55c998 = 1;
        ((E2Vw *)((char *)&g_584ae8 + (12000)))->f518580(0);
        tx = w >> 1;
        ty = h >> 1;
        break;
    case 3:
    case 4:
    case 8:
        map_view_mode = 1;
        g_557308 = 0;
        g_55c998 = 1;
        ((E2Vw *)((char *)&g_584ae8 + (12000)))->f518580(0);
        ok = 0;
        break;
    default:
        map_view_mode = 0;
        g_557308 = 0;
        g_55c998 = 0;
        ((E2Vw *)((char *)&g_584ae8 + (12000)))->f518580(0);
        ok = 0;
        break;
    }
    if (ok) {
        ((E2Vw *)((char *)&g_584ae8 + (12000)))->f519b30(1);
        ((E2Vw *)((char *)&g_584ae8 + (12000)))->f51ab30(tx, ty, 0x140, 0xc0);
    }
}
