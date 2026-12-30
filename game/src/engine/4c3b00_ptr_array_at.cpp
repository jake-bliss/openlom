#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
int *G8Pa::ptr_array_at(int i)
{
    if (i >= 0 && i < cnt && data != 0)
#ifdef __LP64__
        return (int *)((LOM_UNSHIFTED("src/eng/4c3b00_ptr_array_at.cpp:7: +: access through a polymorphic slot"), data + i));
#else
        return data + i;
#endif
    return 0;
}
