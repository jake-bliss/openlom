#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
struct G1BVmW {
    int f4d5f20(unsigned a, int b, int *fp) __asm__("__lom_abi_e0bfe65689");
};
extern G1BVmW *game_script_vm;
int G1BNodeC::event_alarm_node_write(int *fp)
{
    int r = game_script_vm->f4d5f20(w[0], w[(2)], fp);
    if (r == 0)
        return r;
    int *pc = &w[(24)];
    if ((LOM_UNSHIFTED("src/eng/40c650_event_alarm_node_write.cpp:12: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(pc, 4, 1, fp)) == 1) {
        int i = 0;
        if (0 < *pc) {
            int *p = &w[(4)];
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
        return 1 - ((LOM_UNSHIFTED("src/eng/40c650_event_alarm_node_write.cpp:27: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(&idx, 4, 1, fp)) != 1);
    }
    return 0;
}
