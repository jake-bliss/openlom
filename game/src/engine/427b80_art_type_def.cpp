#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/lp64.h"
lom_iptr __cdecl art_type_def(int type)
{
    return ((G1DArtReg *)g_5cd340)->art_type_table_get(type);
}
#ifdef __LP64__
extern "C" int lom_g1c_off(int o)
{
    if (o < 0x24)
        return o;
    if (o >= 0x7c)
        return (int)__builtin_offsetof(G1CRec80, f7c) + o - 0x7c;
    int r = (o - 0x24) % 8;
    return (int)__builtin_offsetof(G1CRec80, vals) + (o - 0x24) / 8 * (int)sizeof(G1CVal) + (r ? (int)__builtin_offsetof(G1CVal, v) + r - 4 : 0);
}
#endif
