#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
struct G1DGs4 : GameState {
    int army_transfer_art_dispatch_4295d0(int *p);
};
int G1DGs4::army_transfer_art_dispatch_4295d0(int *p)
{
    if ((LOM_UNSHIFTED("src/eng/4295d0_army_transfer_art_dispatch_4295d0.cpp:10: []: object of unknown layout"), p[5]) != 0) {
        if (this->army_transfer_artifact_and_wield(p[0], (LOM_UNSHIFTED("src/eng/4295d0_army_transfer_art_dispatch_4295d0.cpp:11: []: object of unknown layout"), p[1]), (LOM_UNSHIFTED("src/eng/4295d0_army_transfer_art_dispatch_4295d0.cpp:11: []: object of unknown layout"), p[2]), (LOM_UNSHIFTED("src/eng/4295d0_army_transfer_art_dispatch_4295d0.cpp:11: []: object of unknown layout"), p[3]), (LOM_UNSHIFTED("src/eng/4295d0_army_transfer_art_dispatch_4295d0.cpp:11: []: object of unknown layout"), p[4])) != 0)
            return 1;
    } else {
        if (this->army_transfer_art_429150_2(p[0], (LOM_UNSHIFTED("src/eng/4295d0_army_transfer_art_dispatch_4295d0.cpp:14: []: object of unknown layout"), p[1]), (LOM_UNSHIFTED("src/eng/4295d0_army_transfer_art_dispatch_4295d0.cpp:14: []: object of unknown layout"), p[2]), (LOM_UNSHIFTED("src/eng/4295d0_army_transfer_art_dispatch_4295d0.cpp:14: []: object of unknown layout"), p[3]), (LOM_UNSHIFTED("src/eng/4295d0_army_transfer_art_dispatch_4295d0.cpp:14: []: object of unknown layout"), p[4])) != 0)
            return 1;
    }
    return 0;
}
