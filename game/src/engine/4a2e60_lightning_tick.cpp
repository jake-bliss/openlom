#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
void G7Sl::lightning_tick()
{
    int off = 0;
    int k = 0;
    if (0 < n0) {
        do {
            G7Ey *a = (G7Ey *)g_state.find(*LOM_I2P(int *, ( ( lom_ix ( off + 4 ) - 4 ) / 88 * 96 + 4 ) + p18), 0);
            G7Ey *b = (G7Ey *)g_state.find(*LOM_I2P(int *, ( ( lom_ix ( off + 0xc ) - 12 ) / 88 * 96 + 12 ) + p18), 0);
            if (a != 0 && b != 0 && (*LOM_I2P(unsigned char *, ( ( lom_ix ( off ) - 0 ) / 88 * 96 + 0 ) + p18) & 2) != 0) {
                if ((~a->f30 & 0x100) == 0 || (~b->f30 & 0x100) == 0) {
                    b->f41dc10(0);
                    (LOM_I2P(G7El *, ( ( lom_ix ( off ) - 0 ) / 88 * 96 + 0 ) + p18))->f4a2d80(0);
                }
                int x;
                if (a->loc == b->loc)
                    x = lom_cld(8, &(a->f44));
                else
                    x = ((G7Map *)&g_state.map)->f4a8b50(a->loc, b->loc);
                if (a->f44 != x) {
                    a->f4193e0(x);
                } else {
                    (LOM_I2P(G7El *, ( ( lom_ix ( off ) - 0 ) / 88 * 96 + 0 ) + p18))->bolt_render();
                    if ((*LOM_I2P(unsigned char *, ( ( lom_ix ( off ) - 0 ) / 88 * 96 + 0 ) + p18) & 4) == 0) {
                        a->f41efa0(*LOM_I2P(unsigned *, ( ( lom_ix ( off ) - 0 ) / 88 * 96 + 0 ) + p18 + 0x14));
                        *LOM_I2P(unsigned *, p18 + ( ( lom_ix ( off) - 0 ) / 88 * 96 + 0 ) ) |= 4;
                    }
                    *LOM_I2P(int *, ( ( lom_ix ( off + 0x24 ) - 36 ) / 88 * 96 + 36 ) + p18) = *LOM_I2P(int *, ( ( lom_ix ( off + 0x24 ) - 36 ) / 88 * 96 + 36 ) + p18) - 1;
                    unsigned char *pb = LOM_I2P(unsigned char *, ( ( lom_ix ( off ) - 0 ) / 88 * 96 + 0 ) + p18);
                    if (*LOM_I2P(int *, ( ( lom_ix ( off + 0x24 ) - 36 ) / 88 * 96 + 36 ) + p18) < 0 || ((*pb & 4) != 0 && *(int *)(pb + 0x14) != a->f544)) {
                        b->f41dc10(0);
                        G7Un *vm = game_script_vm;
                        int v = *LOM_I2P(int *, ( ( lom_ix ( off + 4 ) - 4 ) / 88 * 96 + 4 ) + p18);
                        VM_PUSH_LOCALVAL(vm, 1, v);
                        vm = game_script_vm;
                        v = *LOM_I2P(int *, ( ( lom_ix ( off + 0xc ) - 12 ) / 88 * 96 + 12 ) + p18);
                        VM_PUSH_LOCALVAL(vm, 1, v);
                        lightning_current = LOM_P2I(LOM_I2P(G7El *, ( ( lom_ix ( off ) - 0 ) / 88 * 96 + 0 ) + p18));
                        game_script_vm->f4d05e0(*LOM_I2P(unsigned *, p18 + ( ( lom_ix ( off ) - 0 ) / 88 * 96 + 0 ) + 0x48), LOM_SVSTORED(*LOM_I2P(int *, p18 + ( ( lom_ix ( off ) - 0 ) / 88 * 96 + 0 ) + ( 80 ))));
                        b->f424080();
                        lightning_current = 0;
                        (LOM_I2P(G7El *, ( ( lom_ix ( off ) - 0 ) / 88 * 96 + 0 ) + p18))->f4a2d80(0);
                        n4--;
                    }
                }
            }
            k++;
            off += 0x58;
        } while (k < n0);
    }
}
