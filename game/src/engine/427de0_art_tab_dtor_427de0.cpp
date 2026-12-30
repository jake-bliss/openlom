#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
G1CArtTab::~G1CArtTab()
{
    art_type_table_free();
}
