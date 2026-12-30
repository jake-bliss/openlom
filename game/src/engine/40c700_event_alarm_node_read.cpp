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
int G1BNodeC::event_alarm_node_read(int *fp)
{
    if (game_script_vm->f4d5fa0(this, fp) == 0)
        return 0;
    int *pc = &w[(24)];
    if ((LOM_UNSHIFTED("src/eng/40c700_event_alarm_node_read.cpp:16: io: file image of 4 bytes holds pointers (8 native)"), eng_fread(pc, 4, 1, fp)) == 1) {
        int i = 0;
        if (0 < *pc) {
            int *p = &w[(4)];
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
        return 1 - (({ int t_ = 0; int r_ = eng_fread(&t_, 4, 1, fp); lom_cst(8, &((idx)),  (t_)); r_; }) != 1);
    }
    return 0;
}
