#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct G3LGridB : Map {
    void f456490(int) __asm__("__ZN8G3CMapT222loc_set_terrain_1c0000Ei");
    void touch_cells2_456fe0(int x, int y, int d);
};
void G3LGridB::touch_cells2_456fe0(int x, int y, int d)
{
    if (x >= 0 && x < this->lw && y >= 0 && y < this->lh) {
        f456490(y * this->lw + x);
        if (d == 0) {
            f456490(y * this->lw - 1 + x);
            f456490(y * this->lw + 1 + x);
            for (int i = 0; i < 3; i++) f456490((y + 1) * this->lw + i - 1 + x);
            return;
        }
        if (d == 4) {
            f456490(y * this->lw - 1 + x);
            f456490(y * this->lw + 1 + x);
            for (int i = 0; i < 3; i++) f456490((y - 1) * this->lw + i - 1 + x);
            return;
        }
        if (d == 2) {
            f456490((y - 1) * this->lw + x);
            f456490((y + 1) * this->lw + x);
            for (int i = 0; i < 3; i++) f456490((i - 1 + y) * this->lw - 1 + x);
            return;
        }
        f456490((y - 1) * this->lw + x);
        f456490((y + 1) * this->lw + x);
        for (int i = 0; i < 3; i++) f456490((i - 1 + y) * this->lw + 1 + x);
    }
}
