#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Lst::lst_group_army_count(int idx){ int c = 0; if (idx < 0 || idx >= 10) return 0; for (G6Nd *n = bk[idx].head; n != 0; n = n->next) c++; return c; }
