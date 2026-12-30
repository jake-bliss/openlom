#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
extern GameScript *game_script_vm;
struct G1CVm40ec50 {
    int f4d5f20(int a, int b, int *fp) __asm__("__lom_abi_e0bfe65689");
};
int G1CNodeC::champion_brain_write(int *fp)
{
    if (eng_fwrite(&f00, 4, 1, fp) != 1)
        return 0;
    if (eng_fwrite(&f08, 4, 1, fp) != 1)
        return 0;
    if (eng_fwrite(&f0c, 4, 1, fp) != 1)
        return 0;
    if ((LOM_UNSHIFTED("src/eng/40ec50_champion_brain_write.cpp:14: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(&f10, 4, 1, fp)) == 1) {
        int r = ((G1CVm40ec50 *)game_script_vm)->f4d5f20(c14, c18, fp);
        if (r == 0)
            return r;
        int *pc = &cnt;
        if (eng_fwrite(pc, 4, 1, fp) == 1) {
            int i = 0;
            if (0 < *pc) {
                int *p = arr;
                do {
                    if (eng_fwrite(p, 4, 1, fp) != 1)
                        return 0;
                    i++;
                    p++;
                } while (i < *pc);
            }
            return eng_fwrite(&f04, 4, 1, fp) == 1;
        }
        return 0;
    }
    return 0;
}
