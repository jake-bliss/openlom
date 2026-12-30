#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
struct G6Pl;
struct G6Sw {
    void imp_player_blit(G6Pl *, int, int, int, int);
};
#define BLDG_DRAW(o, a, b, c) ((G6Sw *)(o))->imp_player_blit((G6Pl *)(a), b, c, -1, 1)
#else
#define BLDG_DRAW(o, a, b, c) (o)->b(a, b, c, -1, 1)
#endif
struct O {
    void a(int) __asm__("__ZN4G6Sw23imp_player_set_sequenceEi");
    void b(int, int, int, int, int);
};
struct Self {
    virtual void vp_();
};
struct BldgC : Self {
    virtual int vslot4(lom_iptr a, int b, int c);
};
int BldgC::vslot4(lom_iptr a, int b, int c)
{
    if (!PF(this, O *, 88))
        return 0;
    PF(this, O *, 88)->a(PF(this, unsigned char, 160));
    BLDG_DRAW(PF(this, O *, 88), a, b, c);
    if (PF(this, int, 176) == 10) {
        if (PF(this, unsigned char, 162) & 1) {
            PF(this, O *, 88)->a(1);
            BLDG_DRAW(PF(this, O *, 88), a, b, c);
        }
        if (PF(this, unsigned char, 162) & 2) {
            PF(this, O *, 88)->a(2);
            BLDG_DRAW(PF(this, O *, 88), a, b, c);
        }
        if (PF(this, unsigned char, 162) & 4) {
            PF(this, O *, 88)->a(3);
            BLDG_DRAW(PF(this, O *, 88), a, b, c);
        }
        if (PF(this, unsigned char, 162) & 8) {
            PF(this, O *, 88)->a(4);
            BLDG_DRAW(PF(this, O *, 88), a, b, c);
        }
    }
    return 1;
}

__asm__(".weak_definition __ZTV5BldgC");
