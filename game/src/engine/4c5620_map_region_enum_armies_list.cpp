#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Lst::map_region_enum_armies_list(G9Sc *sc, unsigned tag, int *p3, G9Vm *vm)
{
    if (data != 0) {
        int i = first;
        if (i <= last) {
            G9Tm *tm = (G9Tm *)&region_map;
            do {
                G8Ent *e = data[i];
                if (e != 0 && ((Entity *)e)->class_id == 0) {
                    unsigned u = tm->region_map_id_at_cell(((Entity *)e)->location);
                    if (tm->region_map_get_region(u) == sc) {
                        int ev = ((Entity *)e)->id;
                        if (vm->cnt != 0) {
                            int *st = vm->st;
                            int n = vm->cnt - 1;
                            vm->cnt = n;
                            lom_cst(8, &(st[(((lom_ix(n * 2) * 4 - -8) / 8 * 16 + -16) / 4)]),  (1));
                            lom_cst(8, &(st[(((lom_ix(n * 2 + 1) * 4 - -4) / 8 * 16 + -8) / 4)]),  (ev));
                        } else {
                            vm->f90 = 3;
                            vm->f4d4550();
                            vm->f90 = 0;
                            vm->fa4 = 0;
                        }
                        vm->f4d05e0(tag, p3);
                        int t = vm->f6c;
                        vm->f6c = vm->f70;
                        if (t != 0)
                            return;
                    }
                }
                i++;
            } while (i <= last);
        }
    }
}
