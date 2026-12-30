#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
extern int g_573404;
struct E3Ap {
    void cursor_set_type(int) __asm__("__ZN5G4CUi15cursor_set_typeEj");
};
struct E3Cur {
    void f503040(int) __asm__("__ZN4D1Us8ui_stateEi");
    void ui_update_edge_scroll(int x, int y);
};
void E3Cur::ui_update_edge_scroll(int x, int y)
{
    char *t = (char *)this;
    *(int *)(t + (12008)) = -1;
    int m = *(int *)(t + *(int *)(t + (145464)) * 0x400 + (146212));
    if (m != 2 && m != 3 && m != 5)
        return;
    if (*(int *)(t + (187152)) != 0)
        return;
    if (y < 0x32 && x < 0x32) {
        *(int *)(t + (12008)) = 7;
    } else if (y < 0x32 && x > 0x24e) {
        *(int *)(t + (12008)) = 1;
    } else if (y > 0x1ae && x < 0x32) {
        *(int *)(t + (12008)) = 5;
    } else if (y > 0x1ae && x > 0x24e) {
        *(int *)(t + (12008)) = 3;
    } else if (y == 0) {
        *(int *)(t + (12008)) = 0;
        ((E3Ap *)(t + (153792)))->cursor_set_type(0x3a);
    } else if (y >= 0x1df) {
        *(int *)(t + (12008)) = 4;
        ((E3Ap *)(t + (153792)))->cursor_set_type(0x3d);
    } else if (x == 0) {
        *(int *)(t + (12008)) = 6;
        ((E3Ap *)(t + (153792)))->cursor_set_type(0x3b);
    } else if (x >= 0x27f) {
        *(int *)(t + (12008)) = 2;
        ((E3Ap *)(t + (153792)))->cursor_set_type(0x3c);
    }
    if (x > 0 && y > 0 && x < 0x27f && y < 0x1df) {
        int c = *(int *)(t + (154124));
        if (c == 0x3d || c == 0x3b || c == 0x3c || c == 0x3a)
            f503040(*(int *)(t + (632)));
        *(int *)(t + (12008)) = -1;
        *(int *)(t + (12508)) = 0;
        if (g_573404 != 0) {
            ((Map *)(t + (184536)))->map_update_terrain_ambience();
            g_573404 = 0;
        }
    }
    if (*(int *)(t + (12536)) == 0) {
        *(char *)(t + (143928)) = *(char *)(t + (12008));
        if (*(char *)(t + (12008)) != -1)
            g_573404 = 1;
    }
}
