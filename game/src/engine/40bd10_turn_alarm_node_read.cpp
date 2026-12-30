#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
#ifdef __LP64__
#define FR4(lv) ({ int t_ = 0; int r_ = eng_fread(&t_, 4, 1, fp); (lv) = t_; r_; })
#else
#define FR4(lv) eng_fread(&(lv), 4, 1, fp)
#endif
struct G1BVmR {
    int f4d5fa0(void *a, int *fp) __asm__("__lom_abi_c7e2d13b62");
};
extern G1BVmR *game_script_vm;
int G1BNodeB::turn_alarm_node_read(int *fp)
{
    if (eng_fread(&w[0], 4, 1, fp) != 1)
        return 0;
    if (eng_fread(&w[1], 4, 1, fp) != 1)
        return 0;
    if (eng_fread(&w[2], 4, 1, fp) != 1)
        return 0;
    if (eng_fread(&w[3], 4, 1, fp) == 1) {
        if ((LOM_UNSHIFTED("src/eng/40bd10_turn_alarm_node_read.cpp:20: io: file image of 4 bytes holds pointers (8 native)"), eng_fread(&w[4], 4, 1, fp)) != 1)
            return 0;
        if (game_script_vm->f4d5fa0(&w[(6)], fp) != 0) {
            int *pc = &w[(20)];
            if ((LOM_UNSHIFTED("src/eng/40bd10_turn_alarm_node_read.cpp:24: io: file image of 4 bytes holds pointers (8 native)"), eng_fread(pc, 4, 1, fp)) != 1)
                return 0;
            int i = 0;
            if (0 < *pc) {
                int *p = &w[(10)];
                do {
                    if (eng_fread(p, 4, 1, fp) != 1)
                        return 0;
                    i++;
                    p++;
                } while (i < *pc);
            }
            return 1 - (FR4(idx) != 1);
        }
        return 0;
    }
    return 0;
}
