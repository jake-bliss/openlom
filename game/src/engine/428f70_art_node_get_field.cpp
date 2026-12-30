#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/items/artifacts.h"
struct G1DOb {
    int f4d6220(void *p, int i, lom_iptr v);
    int f4d61e0(void *p, int i, lom_iptr v) __asm__("__ZN10FieldTable8push_idxEP10GameScriptiPv");
};
extern G1DOb art_node_field_table;
struct G1DS18 {
    int f428f20(void *p, int i) __asm__("__ZN6G1DS1618art_type_get_fieldEPvi");
    int art_node_get_field(void *p, int i);
};
int G1DS18::art_node_get_field(void *p, int i)
{
    if (i < 0x15) {
        G1DS18 *d = (G1DS18 *)h427b80(*(int *)this);
        if (d == 0)
            return 0;
        return d->f428f20(p, i);
    }
    return art_node_field_table.f4d61e0(p, i - 0x15, LOM_P2I(this));
}
