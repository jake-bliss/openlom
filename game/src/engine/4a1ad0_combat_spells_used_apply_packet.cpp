#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
int G7Gs::combat_spells_used_apply_packet(char *pkt)
{
    int iVar4;
    lom_iptr iVar3;
    lom_iptr iVar5;
    lom_iptr local_4;
    unsigned uVar2;
    iVar3 = (int)*pkt;
    if ((iVar3 < 0) || (iVar3 >= 16)) {
        local_4 = 0;
    } else {
        local_4 = LOM_P2I(this) + ( ( lom_ix ( iVar3 * 0x1d84 ) - 0 ) / 7556 * 8384 + 0 ) + ( 32256 );
    }
    iVar5 = (int)(LOM_UNSHIFTED("src/eng/4a1ad0_combat_spells_used_apply_packet.cpp:16: []: object of unknown layout"), pkt[0x33]);
    if ((iVar5 < 0) || (iVar5 >= 16)) {
        iVar5 = 0;
    } else {
        iVar5 = LOM_P2I(this) + ( ( lom_ix ( iVar5 * 0x1d84 ) - 0 ) / 7556 * 8384 + 0 ) + ( 32256 );
    }
    if ((local_4 != 0) && (iVar5 != 0)) {
        if ((iVar3 < 0) || (iVar3 >= 16)) {
            iVar3 = 0;
        } else {
            iVar3 = iVar5 + (3440) + ((lom_ix(iVar3 * 0x88) - 0) / 136 * 152 + 0);
        }
        if (iVar3 != 0) {
            iVar4 = 0;
            do {
                uVar2 = (unsigned)(unsigned char)pkt[iVar4 + 1];
                if (uVar2 != 0xff) {
                    if ((LOM_I2P(G7Bits *, iVar3 + ( 128 )))->f4beef0(uVar2) == 0)
                        (LOM_I2P(G7Bits *, iVar3 + ( 128 )))->f4bef40(uVar2);
                }
                iVar4 = iVar4 + 1;
            } while (iVar4 < 0x32);
            iVar3 = (int)(LOM_UNSHIFTED("src/eng/4a1ad0_combat_spells_used_apply_packet.cpp:38: []: object of unknown layout"), pkt[0x33]);
            if ((iVar3 < 0) || (iVar3 >= 16)) {
                iVar3 = 0;
            } else {
                iVar3 = local_4 + (3440) + ((lom_ix(iVar3 * 0x88) - 0) / 136 * 152 + 0);
            }
            if (iVar3 != 0) {
                iVar4 = 0;
                do {
                    uVar2 = (unsigned)(unsigned char)pkt[iVar4 + 0x34];
                    if (uVar2 != 0xff) {
                        if ((LOM_I2P(G7Bits *, iVar3 + ( 128 )))->f4beef0(uVar2) == 0)
                            (LOM_I2P(G7Bits *, iVar3 + ( 128 )))->f4bef40(uVar2);
                    }
                    iVar4 = iVar4 + 1;
                } while (iVar4 < 0x32);
                return 1;
            }
        }
    }
    return 0;
}
