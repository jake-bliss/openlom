#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Ar::quest_list_read(void *fp)
{
    void *f = fp;
    f5397f0(&fp, 4, 1, f);
    if ((int)fp != cap) {
        quest_list_free();
        f4c3ce0(cap);
    }
    f5397f0(&cnt, 4, 1, f);
    f5397f0(data, cap * 4, 1, f);
    return 1;
}
