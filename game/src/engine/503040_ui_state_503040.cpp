#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
struct __attribute__((aligned(8))) D1UiK {
    char p[0x10];
    int cursor_set_type(unsigned) __asm__("__ZN5G4CUi15cursor_set_typeEj");
    int f472df0(int, int) __asm__("__lom_abi_2b12a9cf15");
char lom_gap_0[8]; };
struct __attribute__((aligned(8))) D1Us {
    char p00[0x1b8];
    char lom_gap_0[192]; int f1b8;
    char p1bc[0x2531c - 0x1bc];
    char lom_gap_1[1252]; D1UiK ui;
    int f502e40() __asm__("__ZN5G10Ps13lookup_502e40Ev");
    void f503220(int) __asm__("__ZN5G10R210run_503220Ei");
    int ui_state(int st);
};
#define D1G ((D1UiK *)&g_5a9e04)
int D1Us::ui_state(int st)
{
    f503220(f1b8);
    switch (st) {
    case 0:
        ui.cursor_set_type(0x2b);
        break;
    case 5:
        ui.cursor_set_type(0);
        break;
    case 2:
    case 3:
    case 4:
    case 15:
    case 16:
    case 28:
    case 29:
        {
            int c = f502e40();
            D1UiK *u = &ui;
            u->cursor_set_type(u->f472df0(c, 0));
        }
        break;
    case 8:
    case 9:
        D1G->cursor_set_type(4);
        break;
    case 10:
        D1G->cursor_set_type(0x32);
        break;
    case 13:
        D1G->cursor_set_type(0x10);
        break;
    case 18:
        D1G->cursor_set_type(10);
        break;
    case 12:
        D1G->cursor_set_type(0x2b);
        break;
    case 17:
    case 21:
        D1G->cursor_set_type(0xd);
        break;
    case 7:
    case 22:
        D1G->cursor_set_type(3);
        break;
    case 11:
    case 23:
    case 24:
        D1G->cursor_set_type(0);
        break;
    case 26:
        D1G->cursor_set_type(7);
        break;
    case 27:
        D1G->cursor_set_type(0x2e);
        break;
    case 1:
    case 6:
        break;
    default:
        return 0;
    }
    f1b8 = st;
    return 1;
}
