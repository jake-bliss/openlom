#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
struct G1BVm {
    int f4d5f20(unsigned, int, void *) __asm__("__lom_abi_e0bfe65689");
};
extern G1BVm *game_script_vm;
struct __attribute__((aligned(8))) G1BT {
    char p00[0x10];
    unsigned f10;
    char lom_gap_0[4]; int f14;
    int tick_alarm_node_write(void *fp);
};
int G1BT::tick_alarm_node_write(void *fp)
{
    if (eng_fwrite(this, 4, 1, fp) != 1)
        return 0;
    if (eng_fwrite((char *)this + 4, 4, 1, fp) != 1)
        return 0;
    if (eng_fwrite((char *)this + 8, 4, 1, fp) != 1)
        return 0;
    if (eng_fwrite((char *)this + 0xc, 4, 1, fp) != 1)
        return 0;
    if (game_script_vm->f4d5f20(f10, f14, fp) == 0)
        return 0;
    int *pn = (int *)((char *)this + (76));
    if (eng_fwrite(pn, 4, 1, fp) != 1)
        return 0;
    int i = 0;
    if (0 < *pn) {
        char *p = (char *)this + (32);
        do {
            if (eng_fwrite(p, 4, 1, fp) != 1)
                return 0;
            i++;
#ifdef __LP64__
            p += i == 1 ? 8 : 4;
#else
            p += 4;
#endif
        } while (i < *pn);
    }
    return (({ int t_ = ((G1BNodeA *)this)->idx; eng_fwrite(&t_, 4, 1, fp); }) == 1);
}
