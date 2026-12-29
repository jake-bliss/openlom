#ifndef LOM_NET_RULES_H
#define LOM_NET_RULES_H

#include "lom_enhanced.h"

/* Two players must agree on these; a switch is local only if it cannot reach game state, random numbers or a battle result. */
static const lom_fix_id LOM_NET_MATCHED[] = {
    FIX_TRADE_NOTICE, FIX_ALLY_WARN,   FIX_WALK_X,   FIX_ARCHER_RELOAD,
    FIX_CREATE_ROCKS, FIX_KEY_GUARD,   FIX_NEW_KEYS, FIX_PEGASUS,
};
static const lom_fix_id LOM_NET_LOCAL[] = {
    FIX_HEALTH_BOX, FIX_BATTLE_PORTRAIT, FIX_SAVE_CONFIRM, FIX_PANEL_REFRESH, FIX_MUSIC_STOP, FIX_AUTOSAVE,
};

#endif
