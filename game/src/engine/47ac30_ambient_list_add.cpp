#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CE::ambient_list_add(int v)
{
    if (a[0x33] != 0x32) {
        a[a[0x33] + 1] = v;
        a[0x33] = a[0x33] + 1;
    }
}
