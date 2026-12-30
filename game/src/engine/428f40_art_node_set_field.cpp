#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct G1DOb {
    int f4d6220(void *p, int i, lom_iptr v) __asm__("__ZN10FieldTable7pop_idxEP10GameScriptiPv");
    void f4d61e0(void *p, int i, lom_iptr v);
};
extern G1DOb art_node_field_table;
struct G1DS17 {
    int art_node_set_field(void *p, int i);
};
int G1DS17::art_node_set_field(void *p, int i)
{
    if (i < 0x15)
        return 0;
    return art_node_field_table.f4d6220(p, i - 0x15, LOM_P2I(this));
}
