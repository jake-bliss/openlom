#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
#include "../../include/lom/direct.h"
extern "C" char *strcpy(char *, const char *);
#pragma intrinsic(strcpy)
void J1Sigs2::snet_session_refresh_players()
{
    char *b = (char *)this;
    int hi;
    unsigned n;
    int lo;
    char buf[0x1c];
    *(int *)(b + (12)) = 0;
    f100 = 0;
    lo = 0;
    hi = 0;
    n = 0;
    f5338ac(&lo, &hi, (int *)&n);
    if (n > 0) {
        if (hi - lo + 1 > 0x14)
            return;
        for (int id = lo; (unsigned)id <= (unsigned)hi; id++) {
            if (!f5338a6(id, buf, 0x19)) {
                OutputDebugStringA("player gap\r\n");
                continue;
            }
            if (network_session)
                ((J1Net4b80f0 *)network_session)->f4b80f0(id);
            J1SessEnt *e = (J1SessEnt *)(b + (16)) + f100;
            e->id = id;
            ((J1SessEnt *)(b + (16)) + f100)->idx = f100 + 1;
            strcpy(((J1SessEnt *)(b + (16)) + f100)->name, buf);
            ((J1SessEnt *)(b + (16)) + f100)->z = 0;
            f100++;
            if (id == f2c4)
                f120 = f100;
        }
    }
    ((J1SessBase *)this)->f4b7f90();
}
