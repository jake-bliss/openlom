#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#ifdef __LP64__
#define FR4(lv) ({ int t_ = 0; int r_ = eng_fread(&t_, 4, 1, fp); (lv) = t_; r_; })
#else
#define FR4(lv) eng_fread(&(lv), 4, 1, fp)
#endif
extern GameScript *game_script_vm;
struct G1CVm40deb0 {
    int f4d5fa0(void *out, int *fp) __asm__("__lom_abi_c7e2d13b62");
};
int G1CNodeB::discover_alarm_node_read(int *fp)
{
    if ((LOM_UNSHIFTED("src/eng/40deb0_discover_alarm_node_read.cpp:13: io: file image of 4 bytes holds pointers (8 native)"), eng_fread(&w[0], 4, 1, fp)) != 1)
        return 0;
    if ((LOM_UNSHIFTED("src/eng/40deb0_discover_alarm_node_read.cpp:15: io: file image of 4 bytes holds pointers (8 native)"), eng_fread(&w[(2)], 4, 1, fp)) != 1)
        return 0;
    if ((LOM_UNSHIFTED("src/eng/40deb0_discover_alarm_node_read.cpp:17: io: file image of 4 bytes holds pointers (8 native)"), eng_fread(&w[(4)], 4, 1, fp)) != 1)
        return 0;
    if (((G1CVm40deb0 *)game_script_vm)->f4d5fa0(&w[(6)], fp) != 0) {
        int *pc = &w[(30)];
        if ((LOM_UNSHIFTED("src/eng/40deb0_discover_alarm_node_read.cpp:21: io: file image of 4 bytes holds pointers (8 native)"), eng_fread(pc, 4, 1, fp)) != 1)
            return 0;
        int i = 0;
        if (0 < *pc) {
            int *p = &w[(10)];
            do {
                if (eng_fread(p, 4, 1, fp) != 1)
                    return 0;
                i++;
#ifdef __LP64__
                p += 2;
#else
                p++;
#endif
            } while (i < *pc);
        }
        return FR4(idx) == 1;
    }
    return 0;
}
