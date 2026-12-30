#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
extern char map_entity_table[];
void G7Map::map_path_build_cost_map(char *buf, G7En *e)
{
    int hi = table.max_used;
    int i;
    for (i = lom_cld(8, &(table.first_dynamic)); i <= hi; i++) {
        G7En *o = ((G7Etab *)&map_entity_table)->f4f6000(i);
        if (o != 0 && o->f4 == 0 && o->f48 != e->f48 && (~o->f30 & 0x100) != 0 && o->f407d70() == 0 &&
            o->f407d60() == 0 && o->f407d80() == 0)
            f4b15e0(buf, o);
    }
    i = 0;
    if (0 < loc_count) {
        do {
            if ((*LOM_LOCP(locs, i) & 0x200) != 0)
                buf[i] = (char)0xff;
            i++;
        } while (i < loc_count);
    }
}
