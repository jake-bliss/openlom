#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
struct E3W {
    unsigned f472df0(int, int) __asm__("__lom_abi_2b12a9cf15");
    void cursor_set_type(unsigned) __asm__("__ZN5G4CUi15cursor_set_typeEj");
};
struct E3R {
    int f4f2790(int, int, int) __asm__("__ZN5E3Blk12vm_cb_4f2790Eiii");
};
struct E3Mw {
    int f502e40() __asm__("__ZN5G10Ps13lookup_502e40Ev");
    void f4f07c0(void *) __asm__("__ZN7T4f07c014cls4_tu_4f07c0EP7R4f07c0");
    void f503040(int) __asm__("__ZN4D1Us8ui_stateEi");
    int mouse_up_502eb0(int msg, int x, int y, int z);
};
int E3Mw::mouse_up_502eb0(int msg, int x, int y, int z)
{
    int id = f502e40();
    Entity *a = g_state.lookup_army(y, 0x2f);
    Entity *b = g_state.find(y, 3);
    int st;
    switch (*(int *)((char *)this + (632))) {
    case 2:
        st = (x < 0) + 1;
        break;
    case 3:
        if (y < 0)
            st = 0;
        else if (a != 0)
            st = 1;
        else
            st = b ? 1 : x;
        break;
    case 4:
        if (y < 0 && x < 0)
            st = 0;
        else {
            st = ((E3R *)((char *)this + (488)))->f4f2790(x, y, z);
            if (st != 0) st = 1; else st = 2;
        }
        break;
    default:
        return 0;
    }
    switch (st) {
    case 0: {
        E3W *w = (E3W *)((char *)this + (153792));
        w->cursor_set_type(w->f472df0(id, 0));
        break;
    }
    case 1: {
        E3W *w = (E3W *)((char *)this + (153792));
        w->cursor_set_type(w->f472df0(id, 1));
        break;
    }
    case 2: {
        E3W *w = (E3W *)((char *)this + (153792));
        w->cursor_set_type(w->f472df0(id, 2));
        break;
    }
    default:
        break;
    }
L:
    if (msg == 0x202) {
        if (st == 1) {
            lom_cst(8, &(*(int *)((char *)this + (496))),  (x));
            lom_cst(8, &(*(int *)((char *)this + (520))),  (y));
            lom_cst(8, &(*(int *)((char *)this + (528))),  (z));
            if (*(int *)((char *)this + *(int *)((char *)this + (145464)) * 0x400 + (146212)) == 3)
                lom_cst(8, &(*(int *)((char *)this + (528))),  (0));
            if (a != 0)
                lom_cst(8, &(*(int *)((char *)this + (512))),  (y));
            if (b != 0)
                lom_cst(8, &(*(int *)((char *)this + (504))),  (y));
            f4f07c0((char *)this + (488));
        }
        f503040(0);
    }
    return 1;
}
