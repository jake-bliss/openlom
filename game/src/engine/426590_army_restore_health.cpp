#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/lp64.h"
extern GameScript *game_script_vm;
extern int reset_unit_modifiers_proc, g_5a7cf8;
void G1CArmyC::army_restore_health(int n, unsigned mask)
{
    if (0 < n) {
        int done;
        do {
            int i = 0;
            done = 1;
            if (0 < this->unit_count) {
                G1CSlotQ *s = (G1CSlotQ *)&slots[0];
                do {
                    int lo, hi;
                    if ((mask & (1 << i)) != 0) {
                        s->f522000(&lo, &hi);
                        if (lo < hi) {
                            int r = s->f528320(1);
                            if (r != 0) {
                                GameScript *vm = game_script_vm;
                                VM_PUSH_LOCALVAL(vm, 1, id);
                                vm = game_script_vm;
                                int b = i;
                                VM_PUSH_LOCALVAL(vm, 1, b);
                                game_script_vm->exec_checked(reset_unit_modifiers_proc, LOM_GPAY(g_5a7cf8), -2);
                            }
                            n--;
                            if (n == 0)
                                return;
                            s->f522000(&lo, &hi);
                            if (lo < hi)
                                done = 0;
                        }
                    }
                    i++;
#ifdef __LP64__
                    s = (G1CSlotQ *)lom_slot4c_nextp((char *)s);
#else
                    s++;
#endif
                } while (i < this->unit_count);
            }
        } while (done == 0);
    }
}
