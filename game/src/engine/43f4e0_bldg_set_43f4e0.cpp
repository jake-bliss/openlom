#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct V {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
};
struct Self : V {
    int bldg_set_43f4e0(int a, int b);
};
int Self::bldg_set_43f4e0(int a, int b)
{LOM_UNSHIFTED("src/eng/44f440_net_handle_set_city_building_data.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as A:__ZN4Self15bldg_set_43f4e0Eii:t");
    switch (a) {
    case 0:
        lom_cst(8, &(PF(this, int, 176)),  (b));
        v11();
        return 1;
    case 1:
        lom_cst(8, &(PF(this, int, 184)),  (b));
        v11();
        return 1;
    case 2:
        PF(this, short, 168) = (short)b;
        v11();
        return 1;
    case 3:
        PF(this, short, 170) = (short)b;
        v11();
        return 1;
    }
    return 0;
}
