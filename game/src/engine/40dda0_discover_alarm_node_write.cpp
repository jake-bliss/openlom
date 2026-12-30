#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
extern GameScript *game_script_vm;
struct G1CVm40dda0 {
    int f4d5f20(int a, int b, int *fp) __asm__("__lom_abi_e0bfe65689");
};
int G1CNodeB::discover_alarm_node_write(int *fp)
{
    if ((LOM_UNSHIFTED("src/eng/40dda0_discover_alarm_node_write.cpp:8: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(&w[0], 4, 1, fp)) != 1)
        return 0;
    if ((LOM_UNSHIFTED("src/eng/40dda0_discover_alarm_node_write.cpp:10: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(&w[(2)], 4, 1, fp)) != 1)
        return 0;
    if ((LOM_UNSHIFTED("src/eng/40dda0_discover_alarm_node_write.cpp:12: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(&w[(4)], 4, 1, fp)) != 1)
        return 0;
    int r = ((G1CVm40dda0 *)game_script_vm)->f4d5f20(w[(6)], w[(8)], fp);
    if (r != 0) {
        int *pc = &w[(30)];
        if ((LOM_UNSHIFTED("src/eng/40dda0_discover_alarm_node_write.cpp:17: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(pc, 4, 1, fp)) != 1)
            return 0;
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
        return (LOM_UNSHIFTED("src/eng/40dda0_discover_alarm_node_write.cpp:33: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(&idx, 4, 1, fp)) == 1;
    }
    return r;
}
