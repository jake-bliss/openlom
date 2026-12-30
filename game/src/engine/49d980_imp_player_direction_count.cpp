#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Sw::imp_player_direction_count()
{
    if (sk.src == 0)
        return 0;
    return ((G6Mp *)sk.src)->imp_seq_direction_count(a4);
}
