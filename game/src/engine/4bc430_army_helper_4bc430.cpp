#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
struct R4bc430 { void *graphic_get_bargraph(int) __asm__("__ZN8G6ImpArr20graphic_get_bargraphEi"); };
extern R4bc430 imp_table;
struct A4bc430 { void *army_helper_4bc430(); };
void *A4bc430::army_helper_4bc430()
{
    return imp_table.graphic_get_bargraph(PF(this, int, 5916));
}
#else
struct R4bc430 { void graphic_get_bargraph(int); };
extern R4bc430 imp_table;
struct A4bc430 { void army_helper_4bc430(); };
void A4bc430::army_helper_4bc430()
{
    imp_table.graphic_get_bargraph(PF(this, int, 0x15d4));
}
#endif
