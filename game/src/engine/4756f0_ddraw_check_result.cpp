#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
int __cdecl ddraw_check_result(int hr)
{
    if (hr != 0) {
        f475710(hr);
        return 0;
    }
    return 1;
}
