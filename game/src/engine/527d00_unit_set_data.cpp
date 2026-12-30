#include "../../include/lom/unit.h"
#ifdef __LP64__
#include "../../include/lom/game/core/pools.h"
extern int local_player_record_index;
extern int g_5a8078[];
struct Ub {
    int *find(int) __asm__("__ZN5G12UM20polymorph_table_findEi");
};
struct Self {
    void c1(int) __asm__("__ZN4E4Mv16unit_change_typeEPS_");
    char *c2() __asm__("__ZN5G12Sl21unit_get_figure_groupEv");
    void c3(int) __asm__("__ZN4D2Sy13sl_distributeEi");
    char *c4() __asm__("__ZN5G12Sl7f529140Ev");
    char *c5() __asm__("__ZN5G12Sl7f529180Ev");
    int unit_set_data(int op, int *arg);
};
int Self::unit_set_data(int op, int *arg)
{
    char *self = (char *)this;
    PF(self, int, 112) = -1;
    PF(self, unsigned, 64) |= 8;
    switch (op) {
    case 0x96:
        c1((int)(long)arg);
        return 1;
    case 0x98: {
        (*(int *)((char *)(self) + (8))) = (int)arg;
        char *u = c2();
        if (u != 0 && g_5a8078[local_player_record_index * 0x100] != 3) {
            int i = 0;
            if (0 < PF(u, int, 136)) {
                do {
                    ((lom_iptr *)(void *)(((lom_iptr)u | 0) + 40))[i] = 0;
                    i++;
                } while (i < PF(u, int, 136));
            }
            c3((int)arg);
        }
        return 1;
    }
    case 0x99:
        (*(int *)((char *)(self) + (20))) = (int)arg;
        return 1;
    case 0x9d: {
        char *u = c4();
        if (u != 0) {
#ifdef __LP64__
            *(lom_iptr *)(void *)(((lom_iptr)PF(self, char *, 32) | 0) + 32) = (int)(lom_iptr)arg;
#else
            PF(PF(self, char *, 0x14), int *, 0x10) = arg;
#endif
            int *p = ((Ub *)&g_5cd18c)->find(PF(self, int, 56));
            if (p != 0 && p[2] < 0)
                p[2] = (int)arg;
            return 1;
        }
        break;
    }
    case 0x9f: {
        char *u = c5();
        if (u != 0) {
            lom_cst(8, &(PF(u, int, 40)),  ((long)arg));
            return 1;
        }
        break;
    }
    case 0xa0:
        lom_cst(8, &(PF(self, int, 64)),  ((long)arg));
        return 1;
    }
    return 0;
}
#else
#include "../../include/lom/game/core/engine.h"
extern int local_player_record_index;
extern int g_5a8078[];
struct Ub {
    int *find(int);
};
extern Ub g_5cd18c;
struct Self {
    void c1(int *);
    char *c2();
    void c3(int);
    char *c4();
    char *c5();
    int unit_set_data(int op, int *arg);
};
int Self::unit_set_data(int op, int *arg)
{
    char *self = (char *)this;
    PF(self, int, 0x48) = -1;
    PF(self, unsigned, 0x24) |= 8;
    switch (op) {
    case 0x96:
        c1(arg);
        return 1;
    case 0x98: {
        PF(self, int *, 4) = arg;
        char *u = c2();
        if (u != 0 && g_5a8078[local_player_record_index * 0x100] != 3) {
            int i = 0;
            if (0 < PF(u, int, 0x44)) {
                int *p = (int *)(u + 0x14);
                do {
                    *p = 0;
                    i++;
                    p++;
                } while (i < PF(u, int, 0x44));
            }
            c3((int)arg);
        }
        return 1;
    }
    case 0x99:
        PF(self, int *, 0xc) = arg;
        return 1;
    case 0x9d: {
        char *u = c4();
        if (u != 0) {
            PF(PF(self, char *, 0x14), int *, 0x10) = arg;
            int *p = g_5cd18c.find(PF(self, int, 0x20));
            if (p != 0 && p[2] < 0)
                p[2] = (int)arg;
            return 1;
        }
        break;
    }
    case 0x9f: {
        char *u = c5();
        if (u != 0) {
            PF(u, int *, 0x14) = arg;
            return 1;
        }
        break;
    }
    case 0xa0:
        PF(self, int *, 0x24) = arg;
        return 1;
    }
    return 0;
}
#endif
