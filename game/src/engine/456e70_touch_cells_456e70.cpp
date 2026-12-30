#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct G3LGrid : Map {
    void f456460(int) __asm__("__ZN7G3CMapT22loc_set_terrain_100000Ei");
    void touch_cells_456e70(int x, int y, int d);
};
void G3LGrid::touch_cells_456e70(int x, int y, int d)
{
    if (x >= 0 && x < this->lw && y >= 0 && y < this->lh) {
        f456460(y * this->lw + x);
        if (d == 0) {
            f456460(y * this->lw - 1 + x);
            f456460(y * this->lw + 1 + x);
            for (int i = 0; i < 5; i++) f456460((y + 1) * this->lw + i - 2 + x);
            return;
        }
        if (d == 4) {
            f456460(y * this->lw - 1 + x);
            f456460(y * this->lw + 1 + x);
            for (int i = 0; i < 5; i++) f456460((y - 1) * this->lw + i - 2 + x);
            return;
        }
        if (d == 2) {
            f456460((y - 1) * this->lw + x);
            f456460((y + 1) * this->lw + x);
            for (int i = 0; i < 5; i++) f456460((i - 2 + y) * this->lw - 1 + x);
            return;
        }
        f456460((y - 1) * this->lw + x);
        f456460((y + 1) * this->lw + x);
        for (int i = 0; i < 5; i++) f456460((i - 2 + y) * this->lw + 1 + x);
    }
}
