#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
static_assert(__builtin_offsetof(G5Ui, x0) == (208), "G5Ui x0");
static_assert(sizeof(G5Ui) == (224), "G5Ui size");
static_assert(__builtin_offsetof(G5Ui, m) == sizeof(lom_win), "G5Ui m");
#endif
G5Ui::G5Ui()
{
    surface_memory_bytes = surface_memory_bytes + 0x20;
    m.surface_clear_fields();
    lom_cst(8, &((((lom_win *)(this))->f0c[0].f0)),  (0));
    lom_cst(8, &((((lom_win *)(this))->f0c[1].f0)),  (0));
    lom_cst(8, &((((lom_win *)(this))->f0c[2].f0)),  (0));
    lom_cst(8, &((((lom_win *)(this))->f0c[3].f0)),  (0));
    lom_cst(8, &((((lom_win *)(this))->f0c[4].f0)),  (0));
    lom_cst(8, &((((lom_win *)(this))->f0c[5].f0)),  (0));
    (((lom_win *)(this))->f50) = 0;
    (((lom_win *)(this))->f54) = 0;
    (((lom_win *)(this))->f04) = 0;
    (((lom_win *)(this))->f4c) = 0;
    (((lom_win *)(this))->f00) = 0;
    this->x0 = 0;
    (((lom_win *)(this))->f08) = this->x1 = -1;
}
