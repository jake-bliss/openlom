#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
struct G1DOb {
    int f4d6220(void *p, int i, lom_iptr v);
    int f4d61e0(void *p, int i, lom_iptr v) __asm__("__ZN10FieldTable8push_idxEP10GameScriptiPv");
};
extern G1DOb art_type_field_table;
struct G1DS16 {
    int art_type_get_field(void *p, int i);
};
int G1DS16::art_type_get_field(void *p, int i)
{
    return art_type_field_table.f4d61e0(p, i, LOM_P2I(this));
}
#else
struct G1DOb {
    int f4d6220(void *p, int i, lom_iptr v);
    void f4d61e0(void *p, int i, lom_iptr v);
};
extern G1DOb art_type_field_table;
struct G1DS16 {
    void art_type_get_field(void *p, int i);
};
void G1DS16::art_type_get_field(void *p, int i)
{
    art_type_field_table.f4d61e0(p, i, LOM_P2I(this));
}
#endif
