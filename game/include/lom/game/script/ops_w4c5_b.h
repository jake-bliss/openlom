#pragma once
#pragma once
#include "../records/B487ed0.h"
#include "../records/B48a1b0.h"
#include "../records/B4b40b0.h"
#include "../records/B4b6200.h"
#include "../records/B4c4060.h"
#include "../records/B4c0780.h"
#include "../records/B4a2c40_2.h"
#include "../records/B4b30e0.h"
#include "../records/B4b28b0.h"
extern int g_5aa710;
#include "../records/B4a4100.h"
#include "../records/B4c9990.h"
#include "../records/B4a0ca0.h"
#include "../records/B491cd0.h"
#include "../records/B4aba70.h"
#include "../records/B4abec0.h"
#include "../records/B4bb7b0.h"
extern char g_55d75c[];
#include "../records/B4bbb70.h"
#include "../records/B4c5f90.h"
#include "../records/B498900.h"
#include "../../types/w3a3pad15e0.h"
#include "../records/W3a3PlayerRec.h"
#include "../../types/w3a3memstat.h"
extern W3a3MemStat g_55e7f0[39];
extern W3a3MemStat g_55e928[39];
extern char g_5725ec[], g_55e144[], g_55e14c[], g_55e154[], g_5725dc[], g_5725d0[], g_5725c8[], g_55e0fc[], g_55de90[], g_5725b8[];
extern int g_58787c;
#include "../records/B491ef0.h"
extern char g_5727b4[], g_572798[];
#include "../records/B492940.h"
#include "../records/B492b30.h"
#include "../records/B493420.h"

extern char g_5727d8[];
extern char g_572840[];
extern char g_57282c[];
extern char g_57281c[];
#include "../records/W4c5B495a40.h"
#include "../records/W4c5B495db0.h"
#include "../records/W4c5B496340.h"
extern char msg_bad_arguments[];
#include "../records/W4c5B492e10.h"
#include "../records/W4c5B492ee0.h"
#include "../records/W4c5B492fd0.h"
extern char msg_invalid_parameters[];
#include "../records/W4c5B493110.h"
#include "../records/W4c5B493200.h"
extern char g_5728dc[];
#include "../../types/w4c5_records.h"
#include "../records/W4c5B493360.h"
#define W4C5_PUSH_RAISE_LV(vm, T, P) \
    do { \
        ScriptValue _v; \
        _v.tag = (T); \
        _v.i = (P); \
        int _n = (vm)->sp; \
        if (_n != 0) { \
            _n--; \
            (vm)->sp = _n; \
            (vm)->stack[_n] = _v; \
        } else { \
            (vm)->raise_error(3); \
        } \
    } while (0)
#define W4C5F(p, off) (*(int *)((char *)(p) + (off)))
#include "../records/W4c5U420970.h"
#include "../records/W4c5E446be0.h"
#include "../records/W4c5S521e00.h"
#include "../records/W4c5B4a5170.h"
#include "../records/W4c5B47fe30.h"
extern char g_5ae958[];
extern int map_entity_high_index;
extern int g_5ae998;

#include "../records/W4c5S527.h"
#include "../records/W4c5S527b.h"
extern int g_584690[];
#include "../records/W4c5B4e91a0.h"
#include "../records/W4c5S525.h"
#include "../records/W4c5B492820.h"
#include "../records/W4c5B4ea340.h"
#include "../records/W4c5B4ea470.h"
#define W4C5_POPT(g, v, a) \
    do { \
        if ((g)->sp < (g)->stack_limit) { \
            ScriptValue *_s = (g)->stack; \
            int _n = (g)->sp + 1; \
            (g)->sp = _n; \
            (v) = _s[_n - 1]; \
        } else { \
            (g)->throw_error(6); \
            (v).tag = 0; \
            (v).i = (a).i; \
        } \
    } while (0)
extern char g_573088[];
extern char g_573044[];
#include "../records/W4c5B492790.h"
#include "../records/W4c5B4eb680.h"
#include "../records/W4c5B492100.h"
#include "../records/W4c5B4ecc30.h"
extern char g_5731d8[];
#include "../records/W4c5B4ef8a0.h"
#include "../records/W4c5B4ef8c0.h"
#include "../records/W4c5T4fbed0.h"
#include "../records/W4c5E5071c0.h"
#include "../records/W4c5V4f2050.h"
struct W4c5Sd {
    int a[0x13];
    char lom_gap_0[44]; ScriptValue sv[5];
    int gap[4];
    char lom_gap_1[16]; ScriptValue sv5;
    ScriptValue sv6;
    int tail[6];
    W4c5Sd();
    ~W4c5Sd();
    int f4efff0x(int);
char lom_gap_2[16]; };
#include "../records/W4c5T4efff0.h"
#define W4C5_POPR(g, v, j) \
    do { \
        if ((g)->sp < (g)->stack_limit) { \
            ScriptValue *_s = (g)->stack; \
            int _n = (g)->sp + 1; \
            (g)->sp = _n; \
            (v) = _s[_n - 1]; \
        } else { \
            (g)->raise_error(6); \
            (v).tag = 0; \
            (v).i = (j); \
        } \
    } while (0)
