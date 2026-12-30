#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
int G1DImp::fx_set_set_action(unsigned a)
{
    lom_cst(8, &(w20),  (w20 & 0xfffffffc));
    switch (a) {
    case 0:
        lom_cst(8, &(w4),  (4));
        break;
    case 1:
        lom_cst(8, &(w4),  (2));
        break;
    default: {
        G1DDef *d = g_5cd334.aura_type_table_get(w8);
        if (d != 0)
            lom_cst ( 8 , & ( w4 ) , ( PF((G1DSp *)d, int, 64 ) ));
    }
    }
    if (o10 != 0)
        o10->imp_player_set_sequence(a);
    if (o14 != 0)
        o14->imp_player_set_sequence(a);
    if (o18 != 0)
        o18->imp_player_set_sequence(a);
    if (o1c != 0)
        o14->imp_player_set_sequence(a);
    return 1;
}
