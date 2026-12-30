#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap59.h"

#include "../../include/lom/game/map/terrain.h"
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
#include "../../include/lom/uslot.h"
int G9Pg::f4e7700()
{
    int i = 0;
    if (cnt <= 0) {
        OutputDebugStringA("no ship found!\r\n");
        return -1;
    }
    G9En *e = el;
    do {
        if (e->f415470() != 0)
            return ((G9En *)(USLOT(this, i)))->f4e8bc0();
        i++;
        e++;
    } while (i < cnt);
    OutputDebugStringA("no ship found!\r\n");
    return -1;
}
