#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
#include "../../include/lom/direct.h"
void J1Sigs2::f471250()
{
    int ok = 0;
    int a, b;
    int mine = f390;
    if (mine == ((J1SessBase *)this)->net_local_computer_id()) {
        if (f5338c4(4, &a, 4, &b)) {
            a |= 8;
            if (f5338be(a))
                ok = 1;
        }
    }
    if (!ok)
        DebugBreak();
}
