#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
struct G1BVmW {
    int f4d5f20(unsigned a, int b, int *fp) __asm__("__lom_abi_e0bfe65689");
};
extern G1BVmW *game_script_vm;
struct __attribute__((aligned(8))) G1BNodeD {
    int w[16];
    char lom_gap_0[64]; int f40;
    char lom_gap_1[4]; int f44;
    int move_alarm_node_write(int *fp);
};
int G1BNodeD::move_alarm_node_write(int *fp)
{
    int r = game_script_vm->f4d5f20(w[0], w[(2)], fp);
    if (r == 0)
        return r;
    if ((LOM_UNSHIFTED("src/eng/40d3b0_move_alarm_node_write.cpp:17: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(&w[(4)], 4, 1, fp)) != 1)
        return 0;
    r = game_script_vm->f4d5f20(w[(6)], w[(8)], fp);
    if (r == 0)
        return r;
    int *pc = &w[(30)];
    if ((LOM_UNSHIFTED("src/eng/40d3b0_move_alarm_node_write.cpp:23: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(pc, 4, 1, fp)) == 1) {
        int i = 0;
        if (0 < *pc) {
            int *p = &w[(10)];
            do {
                if (eng_fwrite(p, 4, 1, fp) != 1)
                    return 0;
                i++;
#ifdef __LP64__
                p += 2;
#else
                p++;
#endif
            } while (i < *pc);
        }
        return 1 - (eng_fwrite(&f44, 4, 1, fp) != 1);
    }
    return 0;
}
