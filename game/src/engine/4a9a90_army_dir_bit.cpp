#include "../../include/lom/unit.h"
extern int combat_attacker_player;
struct Army {
    int army_dir_bit(int who, unsigned flags);
};
int Army::army_dir_bit(int who, unsigned flags)
{
    if (who == combat_attacker_player) {
        if (flags & 0x400)
            return 1;
    } else if (flags & 0x800) {
        return 1;
    }
    return 0;
}
