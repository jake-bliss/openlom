extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
static const int lom_cv0[] = {0,12,19248};
static const int lom_cs0[] = {0,4,8};
extern char g_5a8078[];
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/script_push.h"
extern "C" char *__cdecl strcat(char *, const char *);
#pragma intrinsic(strcat)
struct Msg {
    int pl;
    int id;
    int ty;
    int tick;
    int sum[6];
};
struct Ent {
    int w[10];
};
struct Slot {
    int id;
    Ent e[4];
    int fl[6];
    int mask;
};
struct __attribute__((aligned(8))) Pl {
    char p00[0x44];
    char lom_gap_0[60]; char name[0x1d84 - 0x44];
char lom_gap_1[768]; };
struct __attribute__((aligned(8))) Vv {
    int t;
    char lom_gap_0[4]; int v;
};
struct Vm : GameScript {
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d05e0(int a, lom_svpay b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
struct __attribute__((aligned(8))) Net {
    char p00[0x100];
    char lom_gap_0[16]; int cnt;
    char p104[0x120 - 0x104];
    int host;
    char p124[0x390 - 0x124];
    int me;
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
};
struct Gm {
    char *f453ab0() __asm__("__ZN7G2dGame15game_cmd_453ab0Ev");
    int f482af0(const char *) __asm__("__ZN4E2Sv9save_gameEPKc");
};
struct Cn {
    char p00[0x14];
    char lom_gap_0[4]; int act[6];
    Slot slot[100];
    Net *net;
    Slot *net_checksum_find_slot(int id) __asm__("__ZN5G7Sl222net_checksum_find_slotEi");
    Slot *f4b4b90() __asm__("__ZN4G7T17f4b4b90Ev");
    unsigned f4b9870() __asm__("__ZN4G8Cn7f4b9870Ev");
    void f4b4940() __asm__("__Z9g7_4b4940v");
    void net_handle_checksum_packet(Msg *m);
};
extern Pl player_table[];
extern char message_format_buffer[];
extern int net_tick;
extern int local_player_record_index;
extern int g_5a79c4;
extern int net_diverge_proc_value;
extern Vm *game_script_vm;
extern Gm g_5aa12c;
#ifdef __LP64__
char *__cdecl f48a4e0(int, int, int) __asm__("__Z20net_packet_type_namei");
#else
int __cdecl f48a4e0(int, int, int);
#endif
int __cdecl f53a090(char *, const char *, ...);
void *__cdecl f539610(const char *, const char *);
int __cdecl f548ec0(void *);
int __cdecl f548e10(int);
void *__stdcall f533864(int, const char *, int, int);
int __stdcall f53385e(void *, const char *, int, int);
int __cdecl f5397f0(void *, int, int, void *);
int __cdecl f539660(void *, int, int, void *);
int __cdecl f5394d0(void *);
#define PL(x) ((x) - 1 >= 0 && (x) - 1 < 16 ? &player_table[(x) - 1] : (Pl *)0)
#define HID() (net ? net->net_local_computer_id() : 1)
void Cn::net_handle_checksum_packet(Msg *m)
{
    char tmp[0x3e8];
    Slot *s = net_checksum_find_slot(m->id);
    if (s == 0) {
        s = f4b4b90();
        if (s == 0) {
            f53a090(message_format_buffer, "Error: Checksum queue is full for ID #%d...\r\n", m->id);
            return;
        }
        int h = HID();
        s->mask = f4b9870() | (1 << h);
    }
    int h = HID();
    unsigned cur = f4b9870() | (1 << h);
    *(Ent *)((char *)s + m->pl * 0x28 - 0x24) = *(Ent *)m;
    s->id = m->id;
    s->mask &= cur & ~(1 << m->pl);
    int chg = 0;
    int fl = 0;
    for (int i = 0; i < 6; i++) {
        if (act[((lom_cm(lom_cv0, lom_cs0, 3, 20 + lom_ix(i) * 4) - 24) / 4)] == 0)
            continue;
        int h2 = HID();
        unsigned mk = f4b9870() | (1 << h2);
        if (s->fl[i] != 0)
            continue;
        for (int k = 1; k < 5; k++) {
            if (mk & (1 << k)) {
                int sm = s->mask;
                if (!(sm & (1 << k)) && k < 4) {
                    for (int j = k + 1; j - 1 < 4; j++) {
                        if ((mk & (1 << j)) && !(sm & (1 << j))) {
                            int a = s->e[k - 1].w[4 + i];
                            int b = s->e[j - 1].w[4 + i];
                            if (a != b) {
                                s->fl[i] = 1;
                                chg = 1;
                                switch (i) {
                                case 0:
                                    f53a090(message_format_buffer, "* Computer #%d (%s) has a different 'EXE' version than computer #%d (%s) *\r\n", k, PL(k)->name, j, PL(j)->name);
                                    fl = 1;
                                    break;
                                case 1:
                                    f53a090(message_format_buffer, "* Computer #%d (%s) has different 'GS' files than computer #%d (%s) *\r\n", k, PL(k)->name, j, PL(j)->name);
                                    fl = 1;
                                    break;
                                case 2:
                                    f53a090(message_format_buffer, "* Computer #%d (%s) now has a different 'Random-Seed' than computer #%d (%s) *\r\n", k, PL(k)->name, j, PL(j)->name);
                                    break;
                                case 3:
                                    f53a090(message_format_buffer, "* Computer #%d (%s) now has different 'Player-Stats' than computer #%d (%s) *\r\n", k, PL(k)->name, j, PL(j)->name);
                                    break;
                                case 4:
                                    f53a090(message_format_buffer, "* Computer #%d (%s) has different 'IMP' files than computer #%d (%s) *\r\n", k, PL(k)->name, j, PL(j)->name);
                                    break;
                                case 5:
                                    f53a090(message_format_buffer, "* Computer #%d (%s) now has a different 'PlayAnimation Count' than computer #%d (%s) *\r\n", k, PL(k)->name, j, PL(j)->name);
                                    break;
                                }
                                f53a090(tmp, "Value for computer #%d=%d, value for computer #%d=%d\r\nDivergence occurred after processing message ID #%d (%s), which occurred at Tick #%d\r\nDivergence was detected at Tick#%d\r\n", k, a, j, b, s->id, (char *)f48a4e0(m->ty, m->tick, net_tick), m->tick, net_tick);
                                strcat(message_format_buffer, tmp);
                                f4b4940();
                                goto next;
                            }
                        }
                    }
                }
            }
        }
    next:;
    }
    if (s->mask == 0) {
        s->id = 0;
        s->mask = 0;
        for (int q = 0; q < 6; q++)
            s->fl[q] = 0;
    }
    if (chg) {
        Net *n = net;
        int mine = n ? n->me == n->net_local_computer_id() : 1;
        if (mine) {
            if (*(int *)(local_player_record_index * 0x400 + g_5a8078) == 3) {
                void *f = f539610(g_5aa12c.f453ab0(), "rb");
                if (f != 0) {
                    int len = f548e10(f548ec0(f));
                    void *buf = len > 0 ? f533864(len, "C:\\lomse\\source\\storm.h", 0x3fa, 0) : 0;
                    if (buf != 0) {
                        f5397f0(buf, len, 1, f);
                    }
                    f5394d0(f);
                    if (buf != 0) {
                        void *o = f539610("multisav/multi", "wb");
                        if (o != 0) {
                            f539660(buf, len, 1, o);
                            f5394d0(o);
                        }
                        f53385e(buf, "C:\\lomse\\source\\storm.h", 0x3f6, 0);
                    }
                }
            } else {
                g_5aa12c.f482af0("multisav/multi");
            }
        }
        Vm *v = game_script_vm;
        g_5a79c4 = 1;
        int pay = -(fl != 0);
        if (lom_script_push_int(v, 1, pay)) {
        } else {
            v->error_code = 3;
            v->f4d4550();
            v->error_code = 0;
            v->error_aux = 0;
        }
        game_script_vm->f4d05e0(*(int *)&g_5aa168, LOM_GPAY(net_diverge_proc_value));
    }
}
