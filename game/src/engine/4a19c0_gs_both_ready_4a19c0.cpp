#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/late_classes.h"
#include "../../include/lom/gsoff.h"
void J2Gs::f4a19c0()
{
    int x = 0;
    int y = 0;
#ifdef __LP64__
    int p = *(int *)((char *)this + lom_gsoff(0x6a8));
    int q = *(int *)((char *)this + lom_gsoff(0xc84));
    if ((((unsigned char *)this + 0x9520)[p * 8384] & 1) && p != 15)
        x = 1;
    if ((((unsigned char *)this + 0x9520)[q * 8384] & 1) && q != 15)
        y = 1;
#else
    if ((*(unsigned char *)&f[a * 1889] & 1) && a != 15)
        x = 1;
    if ((*(unsigned char *)&f[b * 1889] & 1) && b != 15)
        y = 1;
#endif
    if (x && y)
        ((G7Gs *)this)->combat_spells_used_send();
}
