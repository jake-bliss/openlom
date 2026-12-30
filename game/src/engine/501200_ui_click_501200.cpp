#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
#include "../../include/lom/types/c_g4cuicall.h"
struct __attribute__((aligned(8))) D5En {
    char p00[0x44];
    char lom_gap_0[68]; int f44;
    char lom_gap_1[4]; int f48;
};
struct D5Tb {
    D5En *f482ac0(int id, int k) __asm__("__ZN9GameState4findEii");
};
struct D5Sv : GameState {
    void sel_find_current_army() __asm__("__ZN4G12Z21sel_find_current_armyEv");
    void f52c0c0(int x, int y, int a, int b, int c) __asm__("__ZN4E4Gg14sel_group_moveEiiiii");
    int f52e830(int x, int y, int a) __asm__("__ZN4D2Zn7sq_nearEiii");
    int f52e8f0(int x, int y, int a) __asm__("__ZN4D2Zm12sq_near_unitEiii");
};
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/app_obj.h"
struct __attribute__((aligned(8))) D5Hc : AppObj {
    unsigned f502e40() __asm__("__ZN5G10Ps13lookup_502e40Ev");
    void f502eb0(int a, int b, int c, int d) __asm__("__ZN4E3Mw15mouse_up_502eb0Eiiii");
    void ui_click_501200(int unused, int x, int y);
};
extern int g_573410;
#define D5RT ((G4CUiCall *)((char *)this + 0x2531c))
#define D5TB ((D5Tb *)((char *)this + 0x25644))
#define D5MP ((Map *)((char *)this + 0x29e70))
#define D5SV ((D5Sv *)((char *)this + sel * 0x400 + 0x232a8))
void D5Hc::ui_click_501200(int unused, int x, int y)
{
    int z[2];
    *(volatile int *)&z[0] = 0;
    *(volatile int *)&z[1] = 0;
    int ent;
    int own;
    int cell;
    unsigned u;
    unsigned h;
    D5En *e;
    if (y >= 0x180) {
        ((G4CUiCall *)((char *)this + (153792)))->cursor_set_type(0x2b);
        g_573410 = -999;
        return;
    }
    own = -1;
    ent = ((Map *)((char *)this + (184536)))->find_id(x, y);
    e = ((D5Tb *)((char *)this + (154920)))->f482ac0(ent, 7);
    if (e != 0) {
        own = lom_cld(8, &(e->f48));
        ent = lom_cld(8, &(e->f44));
    }
    if (f1b8 == 10) {
        ((D5Sv *)((char *)this + sel * 0x400 + (145468)))->sel_find_current_army();
        ((D5Sv *)((char *)this + sel * 0x400 + (145468)))->f52c0c0(x, y, 1, 0, 0);
        f1b8 = 0;
        return;
    }
    g_573410 = ent;
    switch (f1b8) {
    case 2:
    case 4:
        cell = ((Map *)((char *)this + (184536)))->map_loc_at_screen(x, y);
        f502eb0(0x200, cell, ent, own);
        return;
    case 3:
        cell = -1;
        f502eb0(0x200, cell, ent, own);
        return;
    case 5:
        ((D5Tb *)((char *)this + (154920)))->f482ac0(ent, 0);
        if (ent == -1)
            u = 2;
        else
            u = 1;
        break;
    default:
        return;
    case 7:
    case 0x16:
        if (ent < 0) {
            u = 3;
        } else {
            e = ((D5Tb *)((char *)this + (154920)))->f482ac0(ent, 0);
            if (e == 0)
                u = 3;
            else if (e->f48 == ((D5Sv *)((char *)this + sel * 0x400 + (145468)))->f0)
                u = 5;
            else
                u = 6;
        }
        break;
    case 0xb:
    case 0xd:
    case 0x11:
    case 0x12:
    case 0x15:
    case 0x17:
    case 0x18:
    case 0x1a:
        u = 0;
        if (ent >= 0) {
            e = ((D5Tb *)((char *)this + (154920)))->f482ac0(ent, 0);
            if (e == 0)
                u = 2;
            else if (e->f48 != ((D5Sv *)((char *)this + sel * 0x400 + (145468)))->f0)
                u = 1;
            else
                u = 2;
        }
        break;
    case 0x1b:
        if (ent == -1)
            u = 0x2e;
        else
            u = 0x2b;
        break;
    case 0x1c:
        h = f502e40();
        if (ent == -1) {
            if (((D5Sv *)((char *)this + sel * 0x400 + (145468)))->f52e830(x, y, 0) != 0) {
                u = ((G4CUiCall *)((char *)this + (153792)))->f472df0(h, 1);
                ((G4CUiCall *)((char *)this + (153792)))->cursor_set_type(u);
                return;
            }
        }
        u = ((G4CUiCall *)((char *)this + (153792)))->f472df0(h, 2);
        ((G4CUiCall *)((char *)this + (153792)))->cursor_set_type(u);
        return;
    case 0x1d: {
        int s = sel;
        char *pl;
        if (s < 0 || s > 15)
            pl = 0;
        else
#ifdef __LP64__
            pl = (char *)&g_state.players[s];
#else
            pl = (char *)&g_state + 0x5068 + s * 0x1d84;
#endif
        if (pl != 0) {
            h = *(unsigned *)(pl + (5880));
            if (ent == -1) {
                u = ((G4CUiCall *)((char *)this + (153792)))->f472df0(h, 2);
                ((G4CUiCall *)((char *)this + (153792)))->cursor_set_type(u);
                return;
            }
            if (((D5Sv *)((char *)this + sel * 0x400 + (145468)))->f52e8f0(x, y, 0) != 0) {
                u = ((G4CUiCall *)((char *)this + (153792)))->f472df0(h, 1);
                ((G4CUiCall *)((char *)this + (153792)))->cursor_set_type(u);
                return;
            }
            u = ((G4CUiCall *)((char *)this + (153792)))->f472df0(h, 2);
            ((G4CUiCall *)((char *)this + (153792)))->cursor_set_type(u);
            return;
        }
        u = 0x2c;
        break;
    }
    }
    ((G4CUiCall *)((char *)this + (153792)))->cursor_set_type(u);
}
#ifdef __LP64__
extern "C" char *lom_player_at(int i)
{
    return (char *)&g_state.players[i];
}
#endif
