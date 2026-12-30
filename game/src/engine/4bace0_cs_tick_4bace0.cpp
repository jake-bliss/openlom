#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/save_load.h"
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
#include "../../include/lom/types/c_d4cscall.h"
extern const char ai_plan_attack_msg_tick_cancelled[];
extern int g_5cca50;
void __cdecl f4bb020(void *, int *);
struct E2Mg {
    int path_job_has_request() __asm__("__ZN5G4CL120path_job_has_requestEv");
    int path_job_has_result() __asm__("__ZN5G4CL219path_job_has_resultEv");
    void path_job_submit_request(void *p) __asm__("__ZN5G4CLQ23path_job_submit_requestEPv");
};
extern E2Mg g_5cc9e8;
extern EntityTable map_entity_table;
struct E2Cv {
    unsigned region_map_id_at_cell(int i) __asm__("__ZN4G9Tm21region_map_id_at_cellEi");
    void *region_map_get_region(unsigned i) __asm__("__ZN4G9Tm21region_map_get_regionEi");
#ifdef __LP64__
                    
#endif
};
struct __attribute__((aligned(8))) E2Ow {
    char p[0xb8];
    E2Cv *region_map_get() __asm__("__ZN4G9Ob14region_map_getEv");
    char lom_gap_0[68]; int fb8;
    int f51d580(int *e) __asm__("__ZN4D2Dk16chk_diplo_51d580EP5D2Dun");
    void f51d200(unsigned *out, int n) __asm__("__ZN4D2Ec14ev_call_51d200EP4D2Svi");
    void f51cd20(int v) __asm__("__ZN3D2Q16slot_sums_51cd20Ei");
    void f51c6b0() __asm__("__ZN4G11C16ai_advance_phaseEv");
};
struct E2Vq {
    void f4d05e0(unsigned tag, int *p) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
extern E2Vq *game_script_vm;
struct E2Pr {
    int *a, *b;
};
struct E2Job {
    int a, b1, b2, w0c, x, y, w18, w1c, w20;
    char pad[0xec - 0x24];
    int fl;
    void (__cdecl *fn)(void *, int *);
    void *cs;
};
struct E2Cs : D4CsCall {
    char p0[0x18];
    int st;
    E2Ow *own;
    int id;
    int id2;
    int best;
    int tgt;
    int *arr;
    int n;
    int w38;
    int ticks;
    void cs_tick();
};
void E2Cs::cs_tick()
{
    EnterCriticalSection(this);
    int s0 = st;
    LeaveCriticalSection(this);
    if (s0 == 3) {
        int t = ++ticks;
        if (t > 100 && g_5cc9e8.path_job_has_request() == 0 && g_5cc9e8.path_job_has_result() == 0 && g_5cca50 == 0) {
            EnterCriticalSection(this);
            int was = 0;
            if (st == 3) {
                st = 4;
                was = 1;
            }
            LeaveCriticalSection(this);
            if (was) {
                OutputDebugStringA(ai_plan_attack_msg_tick_cancelled);
                return;
            }
        }
    } else {
        if (st == 0)
            f4baa90();
        if (st == 4) {
            int sum = 0;
            int i = 0;
            if (n > 0) {
                int off = 0;
                do {
                    if (g_state.lookup_army(*(int *)((char *)arr + off), 0x2f) != 0) {
                        int *e = (int *)((char *)arr + off);
                        int d = e[2];
                        if (d < 0x7ffffffe)
                            sum += e[3] / (d + 1);
                    }
                    i++;
                    off += 0x10;
                } while (i < n);
            }
            if (sum > best) {
                best = sum;
                id2 = id;
            }
            int j = 0;
            if (n > 0) {
                int off = 0;
                do {
                    j++;
                    *(int *)((char *)arr + off + 8) = 0x7ffffffe;
                    off += 0x10;
                } while (j < n);
            }
            st = 1;
        }
        E2Pr pr;
        int *ent;
        if (st == 1) {
            ent = (int *)map_entity_table.entity_table_next_of_class((int *)g_state.find(id, 3), 3);
            if (ent != 0) {
                do {
                    if (own->f51d580(ent) == 0) {
                        id = lom_cld(8, &(*(int *)((char *)ent + (80))));
                        break;
                    }
                    ent = map_entity_table.entity_table_next_of_class(ent, 3);
                } while (ent != 0);
            }
            st = ent != 0 ? 2 : 5;
        } else
            ent = pr.a;
        int s = st;
        if (s == 2) {
            int *a = (int *)g_state.lookup_army(tgt, 0x2f);
            if (a == 0) {
                st = 5;
                return;
            } else {
                E2Job job;
                job.x = lom_cld(8, &(*(int *)((char *)a + (56))));
                job.y = lom_cld(8, &(*(int *)((char *)ent + (56))));
                job.a = lom_cld(8, &(*(int *)((char *)a + (80))));
                job.b1 = -1;
                job.b2 = -1;
                job.w18 = 0;
                job.w1c = -1;
                job.w20 = -1;
                job.fl = 0x20;
                (void)0;
                { extern void lom_job_set(void *, int, int) __asm__("_lom_job_set"); extern int lom_cb_reg(void *) __asm__("_lom_cb_reg"); lom_job_set(&job, 1, lom_cb_reg(this)); }
                EnterCriticalSection(this);
                st = 3;
                ticks = 0;
                g_5cc9e8.path_job_submit_request(&job);
                LeaveCriticalSection(this);
                return;
            }
        }
        if (s == 5) {
            int *p = (int *)g_state.find(id2, 3);
            if (p == 0) {
                own->fb8 = -1;
            } else {
                E2Cv *cv = own->region_map_get();
                int *c = (int *)cv->region_map_get_region(cv->region_map_id_at_cell(*(int *)((char *)p + (56))));
                if (c == 0)
                    own->fb8 = -1;
                else
                    own->fb8 = c[(7)];
            }
            own->f51d200((unsigned *)&pr, 4);
            game_script_vm->f4d05e0((unsigned)pr.a, pr.b);
            if (own->fb8 >= 0)
                own->f51cd20(own->fb8);
            st = 6;
            own->f51c6b0();
            return;
        }
        if (s == 6)
            own->f51c6b0();
    }
}
