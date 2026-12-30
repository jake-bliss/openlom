#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#define F(T, o) (*(T *)((char *)this + (o)))
void City::vslot11()
{LOM_UNSHIFTED("src/eng/44f2a0_world_give_building.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as A:__ZN4City7vslot11Ev:t");
    BldgC tmp;
    F(short, 288) = (short)f74;
    F(short, 290) = (short)f80;
    lom_cst(8, &((*(int *)((char *)this + (272)))),  ((*(int *)((char *)this + (176)))));
    lom_cst(8, &((*(int *)((char *)this + (312)))),  ((lom_cld(8, &(*(int *)((char *)this + (56)))))));
    tmp.f40 = ( lom_cld ( 8 , & F(int, 128 ) ));
    tmp.m43bac0((int *)&F(int, 272));
    tmp.m43bdc0();
    lom_delete(spr);
    spr = tmp.spr;
    tmp.spr = 0;
}
