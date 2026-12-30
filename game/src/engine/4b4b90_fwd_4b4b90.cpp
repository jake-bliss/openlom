#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#ifdef __LP64__
extern "C" char *_ZN4G7T122net_checksum_find_slotEi(G7T1 *t, int id) __asm__("__ZN5G7Sl222net_checksum_find_slotEi");
extern "C" char *_ZN4G7T17f4b4b90Ev(G7T1 *t);
extern "C" char *_ZN4G7T17f4b4b90Ev(G7T1 *t)
{
    return _ZN4G7T122net_checksum_find_slotEi(t, 0);
}
#else
void G7T1::f4b4b90()
{
    net_checksum_find_slot(0);
}
#endif
