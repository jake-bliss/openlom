#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
int G4CCom::path_request_submit(int *p, unsigned fl)
{
    int b[62];
    if (p == 0) {
        b[59] = 0x100;
        lq.path_job_submit_request(b);
        return 1;
    }
    for (int i = 0; i < 59; i++)
        b[i] = p[i];
    b[59] = fl;
    if ((fl & 1) == 0) {
        G4CEn *e = f485080(b[0], 0x2f);
        if (e == 0)
            return 0;
        if (e->f1c == p[5]) {
            if (e->f420890(p[5]) == 0) {
                lom_cst(8, &(e->f30),  (e->f30 & 0xfffffffd | 0x80));
                return 0;
            }
        }
        lom_cst(8, &(e->f30),  (e->f30 | 2));
    }
    if (lq.path_job_submit_request(b) == 0) {
        G4CEn *e = f485080(b[0], 0x2f);
        if (e != 0)
            lom_cst(8, &(e->f30),  (e->f30 & 0xfffffffd | 0x80));
    }
    return 1;
}
