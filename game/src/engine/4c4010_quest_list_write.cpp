#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Ar::quest_list_write(void *fp)
{
    void *f = fp;
    f539660(this, 4, 1, f);
    f539660(&cnt, 4, 1, f);
    f539660(data, cap * 4, 1, f);
    return 1;
}
