#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern char map_entity_table[];
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#define PI lom_iptr
#else
#define PI int
#endif
void G8Ev::f4ba910(PI a)
{
    G2C(unsigned long, 32) = GetTickCount();
    ((G8Q6 *)&map_entity_table)->f4fbc50(a);
    G2C(int, 40) = 1;
}
