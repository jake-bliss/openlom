#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Pa::f4c3b60(int i)
{
    if (i >= 0 && i < cnt && data != 0) {
        int *p = ptr_array_at(i);
        if (p != 0 && ((G8Is *)p)->f4c3980() != 0)
            return 1;
    }
    return 0;
}
