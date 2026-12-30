#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
struct R5a {
    void *graphic_get_bargraph(int) __asm__("__ZN8G6ImpArr20graphic_get_bargraphEi");
};
extern R5a imp_table;
struct H4bc {
    void *army_helper_4bc410();
};
void *H4bc::army_helper_4bc410()
{
    return imp_table.graphic_get_bargraph(EF(int, 5912));
}
#else
struct R5a {
    void graphic_get_bargraph(int);
};
extern R5a imp_table;
struct H4bc {
    void army_helper_4bc410();
};
void H4bc::army_helper_4bc410()
{
    imp_table.graphic_get_bargraph(EF(int, 0x15d0));
}
#endif
