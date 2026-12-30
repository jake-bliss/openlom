#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct E1Sb {
    void f4bef40(int a) __asm__("__ZN4G8Bs7f4bef40Ei");
};
struct __attribute__((aligned(8))) E1Un {
    char p0[0x40];
    int f40; int  f44; int  f48;
    char p4c[0x88 - 0x4c];
char lom_gap_0[16]; };
struct __attribute__((aligned(8))) E1Pl {
    char p0[0x34];
    char lom_gap_0[52]; E1Sb sb;
    char p35[0xcfc - 0x35];
    char lom_gap_1[16]; int fcfc;
    char pd00[4];
    int fd04; int  fd08; int  fd0c;
    char pd10[0xd28 - 0xd10];
    E1Un u[16];
    int f15a8;
    char p15ac[0x15d8 - 0x15ac];
    unsigned f15d8;
    char p15dc[0x1d84 - 0x15dc];
char lom_gap_2[500]; };
struct __attribute__((aligned(8))) E1City {
    char p0[0x68];
    char lom_gap_0[72]; int f68;
};
#ifdef __LP64__
#include "../../include/lom/lp64.h"
void __stdcall g7_4a1c10(lom_iptr a, lom_iptr b, int bit);
#endif
struct E1Cb : GameState {
    void f4a1c10(E1Pl *a, E1Pl *b, int v);
};
struct E1Ev {
    short w;
    short x;
    char k;
    char y;
};
struct E1Fb {
    int id0; int  id1; int  i2; int  i3;
    char p10[0x28 - 0x10];
    E1Ev ev[2][7];
    void barter_apply_unit_transfers() __asm__("__ZN9G2aBarter27barter_apply_unit_transfersEv");
    void f4317f0(E1Pl *d, E1Pl *s, int v) __asm__("__ZN12D3This4317f023barter_pick_army_4317f0ElPci");
    int trade_apply();
};
extern E1Pl player_table[16];
extern E1Cb g_5aa12c;
#define E1PL(k) (((k) < 0 || (k) >= 16) ? (E1Pl *)0 : &player_table[k])
#define E1UN(p, k) (((k) < 0 || (k) >= 16) ? (E1Un *)0 : &(p)->u[k])
#define E1CASE(CFC, UF, ENUM) \
    case ENUM: \
        X->CFC += e->w * 256; \
        X->f15d8 |= fl; \
        Y->CFC += e->w * -256; \
        Y->f15d8 |= fl; \
        un = E1UN(X, Y->f15a8); \
        if (un != 0) { \
            un->UF -= e->w; \
            if (un->UF < 0) \
                un->UF = 0; \
        } \
        un = E1UN(Y, X->f15a8); \
        if (un != 0) \
            un->UF += e->w; \
        break;
int E1Fb::trade_apply()
{LOM_UNSHIFTED("src/eng/431310_trade_apply_431310.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as T:E1City@src/eng/431310_trade_apply_431310.cpp");
    barter_apply_unit_transfers();
    int pass = 0;
    do {
        E1Pl *X;
        E1Pl *Y;
        if (pass == 0) {
            g_5aa12c.find_2(id0, 0);
            g_5aa12c.find_2(id1, 0);
            X = E1PL(i2);
            Y = E1PL(i3);
        } else {
            g_5aa12c.find_2(id0, 0);
            g_5aa12c.find_2(id1, 0);
            Y = E1PL(i2);
            X = E1PL(i3);
        }
        int cnt = 7;
        E1Ev *e = &ev[pass != 0][0];
        do {
            E1Un *un; unsigned fl = 0x40;
            int *r;
            switch (e->k) {
            case 0:
            case 5:
            case 10:
                break;
                E1CASE(fcfc, f48, 1)
                E1CASE(fd04, f40, 2)
                E1CASE(fd08, f44, 3)
            case 4:
                X->fd0c += e->w * 256;
                X->f15d8 |= fl;
                Y->fd0c += e->w * -256;
                Y->f15d8 |= fl;
                break;
            case 6:
                X->sb.f4bef40(e->w);
#ifdef __LP64__
                g7_4a1c10((lom_iptr)Y, (lom_iptr)X, e->w);
#else
                g_5aa12c.f4a1c10(Y, X, e->w);
#endif
                break;
            case 7:
                f4317f0(Y, X, e->w);
                break;
            case 8:
                r = g_5aa12c.find_2(e->w, 3);
                if (*(Entity **)((char *)r + (136)) != 0)
                    (*(Entity **)((char *)r + (136)))->army_exit_site();
#ifdef __LP64__
                ((E1City *)r)->f68 = X->f15a8;
#else
                *(int *)((char *)r + 0x68) = X->f15a8;
#endif
                ((Entity *)r)->city_annexes_set_owner(X->f15a8);
                break;
            case 9:
                r = g_5aa12c.find_2(e->w, 2);
                if (*(Entity **)((char *)r + (144)) != 0)
                    (*(Entity **)((char *)r + (144)))->army_exit_site();
                lom_cst(8, &(*(int *)((char *)r + (152))),  (X->f15a8));
                ((Entity *)r)->building_annexes_set_owner(X->f15a8);
                break;
            case 11:
                r = g_5aa12c.find_2(e->w, 1);
                if (*(Entity **)((char *)r + (176)) != 0)
                    (*(Entity **)((char *)r + (176)))->army_exit_site();
                *(int *)((char *)r + (184)) = X->f15a8;
                break;
            }
            e++;
            cnt--;
        } while (cnt != 0);
        pass++;
    } while (pass < 2);
    return 1;
}
