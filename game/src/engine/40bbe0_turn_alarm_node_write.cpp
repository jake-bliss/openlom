#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
struct G1BVmW {
    int f4d5f20(unsigned a, int b, int *fp) __asm__("__lom_abi_e0bfe65689");
};
extern G1BVmW *game_script_vm;
int G1BNodeB::turn_alarm_node_write(int *fp)
{
    if (eng_fwrite(&w[0], 4, 1, fp) != 1)
        return 0;
    if (eng_fwrite(&w[1], 4, 1, fp) != 1)
        return 0;
    if (eng_fwrite(&w[2], 4, 1, fp) != 1)
        return 0;
    if (eng_fwrite(&w[3], 4, 1, fp) != 1)
        return 0;
    if ((LOM_UNSHIFTED("src/eng/40bbe0_turn_alarm_node_write.cpp:16: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(&w[4], 4, 1, fp)) != 1)
        return 0;
    int r = game_script_vm->f4d5f20(w[(6)], w[(8)], fp);
    if (r == 0)
        return r;
    int *pc = &w[(20)];
    if ((LOM_UNSHIFTED("src/eng/40bbe0_turn_alarm_node_write.cpp:22: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(pc, 4, 1, fp)) != 1)
        return 0;
    int i = 0;
    if (0 < *pc) {
        int *p = &w[(10)];
        do {
            if (eng_fwrite(p, 4, 1, fp) != 1)
                return 0;
            i++;
            p++;
        } while (i < *pc);
    }
    return 1 - ((LOM_UNSHIFTED("src/eng/40bbe0_turn_alarm_node_write.cpp:34: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(&idx, 4, 1, fp)) != 1);
}
