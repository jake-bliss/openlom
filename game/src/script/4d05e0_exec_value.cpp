#include "../../include/lom/unit.h"
static const int lom_cn0[] = {0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,120,128,136,144,152,160,176,208,224,232,256,264,272,280,296,304,312,320,328,336,344,352,360,368,376,384,392,400,408,416,424,432,440,448,456,464,472,480,488,496,504,512,520,528,536,544,552,560,568,576,584,592,600,608,616,624,632,640,648,656,664,672,680,688,696,704,712,720,728,736,744,752,760,768,776,784,792,800,808,816,824,832,840,848,856,864,872,880,888,896,904,912,920,928,936,944,952,960,968,976,984,992,1000,1008,1016,1024,1032,1040,1048,1056,1064,1072,1080,1088,1096,1104,1112,1120,1128,1136,1144,1152,1160,1168,1176,1184,1192,1200,1208,1216,1224,1232,1240,1248,1256,1264,1272,1280,1288,1296,1304,1312,1320,1328,1336,1344,1352,1360,1368,1376,1384,1392,1400,1408,1416,1424,1432,1440,1448,1456,1464,1472,1480,1488,1496,1504,1512,1520,1528,1536,1544,1552,1560,1568,1576,1584,1592,1600,1608,1616,1624,1632,1640,1648,1656,1664,1672,1680,1688,1696,1704,1712,1720,1728,1736,1744,1752,1760,1768,1776,1784,1792,1800,1808,1816,1824,1832,1840,1848,1856,1864,1872,1880,1888,3080,3096,3104,3592,3600,3616,3632,3640};
#include "../../include/lom/maps/offmap243.h"

#include "../../include/lom/game/script/machine.h"
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
extern "C" void lom_wd_top(void *gs, int enter);
extern "C" void lom_bad_tag(unsigned tag, long payload, int idx, int depth);
extern "C" void lom_wd_item(unsigned tag, int lo, int idx, int depth, const char *name);
#endif
void GameScript::exec_value_sv(ScriptValue v)
{
#ifdef __LP64__
    lom_wd_top(this, 1);
#endif
    unsigned tag = v.tag;
    lom_svpay payload = LOM_SVV(v);
    if ((tag & 0xff) == 6 && !(tag & 0x100)) {
        ScriptProc *proc = LOM_SVS(ScriptProc *, v);
        int saved = trace_index;
        if (saved < 100) {
            lom_cst(8, &(trace[saved].tag),  (tag));
            LOM_SVW(trace[saved], LOM_SVV(v));
            trace_index++;
        }
        proc->hits++;
        unsigned long t0 = GetTickCount();
        for (int i = 0; i < proc->count; i++) {
            lom_cst(lom_cnw(lom_cn0, 237, (char *)&(trace_aux[((lom_cm(lom_offmap243_v, lom_offmap243_s, 243, 968 + lom_ix(trace_index - 1) * 4) - 1896) / 4)]) - (char *)(trace_aux) + 1896), &(trace_aux[((lom_cm(lom_offmap243_v, lom_offmap243_s, 243, 968 + lom_ix(trace_index - 1) * 4) - 1896) / 4)]),  (i));
            unsigned t = proc->items[i].tag;
            lom_svpay p = LOM_SVV(proc->items[i]);
            switch (t & 0xff) {
            case 1: case 2: case 3: case 4: case 6: case 7: case 8: case 10: case 12: case 14:
#ifdef _WIN32
                push(proc->items[i].tag, LOM_SVV(proc->items[i]));
#else
                push_value(proc->items[i]);
#endif
                break;
            case 5:
                cur_token = proc->items[i];
#ifdef __LP64__
                lom_wd_item(t, LOM_SVLO(p), i, saved, names[LOM_SVLO(p)]->name);
#endif
                if (t & 0x100) {
                    push(t, p);
                } else {
                    ScriptDictEntry *e = dict_find_stack(t, LOM_SVLO(p));
                    if (!e) {
                        ScriptValue u;
                        u.tag = t;
                        LOM_SVW(u, p);
                        undef_name = u;
                        raise_error(0x11);
                    } else {
#ifdef _WIN32
                        exec_value_sv(e->value);
#else
                        exec_value(e->value.tag, LOM_SVV(e->value));
#endif
                    }
                }
                break;
            case 9:
                cur_token = proc->items[i];
#ifdef __LP64__
                lom_wd_item(t, LOM_SVLO(p), i, saved, 0);
#endif
                exec_native(t, p);
                break;
            case 0xb:
                cur_token = proc->items[i];
                exec_array_end(t, p);
                break;
            case 0xd:
                cur_token = proc->items[i];
                exec_proc_end(t, p);
                break;
            case 0xf:
                cur_token = proc->items[i];
                exec_dict_end(t, p);
                break;
            case 0:
                break;
            default:
#ifdef __LP64__
                lom_bad_tag(t, (long)LOM_SVLO(p), i, saved);
#endif
                throw_error(0x13);
                break;
            }
            if (error_code && !error_aux)
                report();
            if (exit_flag)
                break;
        }
        proc->ms += GetTickCount() - t0;
        trace_index = saved;
    } else {
        switch (tag & 0xff) {
        case 1: case 2: case 3: case 4: case 6: case 7: case 8: case 10: case 12: case 14:
            push(tag, payload);
            break;
        case 5:
            cur_token = v;
            if (tag & 0x100) {
                push(tag, payload);
            } else {
                ScriptDictEntry *e = dict_find_stack(tag, LOM_SVLO(payload));
                if (!e) {
                    undef_name = v;
                    raise_error(0x11);
                } else {
#ifdef _WIN32
                    exec_value_sv(e->value);
#else
                    exec_value(e->value.tag, LOM_SVV(e->value));
#endif
                }
            }
            break;
        case 9:
            cur_token = v;
            exec_native(tag, payload);
            break;
        case 0xb:
            cur_token = v;
            exec_array_end(tag, payload);
            break;
        case 0xd:
            cur_token = v;
            exec_proc_end(tag, payload);
            break;
        case 0xf:
            cur_token = v;
            exec_dict_end(tag, payload);
            break;
        case 0:
            break;
        default:
#ifdef __LP64__
            lom_bad_tag(tag, (long)LOM_SVLO(payload), -1, 0);
#endif
            throw_error(0x13);
            break;
        }
        if (error_code && !error_aux)
            report();
    }
#ifdef __LP64__
    lom_wd_top(this, 0);
#endif
}
