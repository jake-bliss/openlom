extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
struct E3Cs {
    int *f485080(int, int) __asm__("__ZN9GameState11lookup_armyEii");
    int *f44c0c0(int, int *) __asm__("__lom_abi_b4127da079");
};
struct E3Qc {
    int ring_queue_count() __asm__("__ZN6G9Ring16ring_queue_countEv");
};
extern E3Cs g_5aa12c;
extern E3Qc net_packet_queue;
extern GameScript *game_script_vm;
struct __attribute__((aligned(8))) E3Cp {
    int w[15];
char lom_gap_0[60]; };
struct E3Rc {
    int w[15];
    char lom_gap_0[60]; int a; lom_iptr b;
    E3Rc *next;
};
extern E3Cp spell_cast_data;
struct E3Qu {
    E3Rc *head;
    int *pend;
    int spell_queue_pump();
};
#ifdef __LP64__
struct LomEv4ef340 {
    long f[16];
};
#define EVF(p, i) (*(int *)&((LomEv4ef340 *)(p))->f[i])
#define EVNEXT(p) (*(int **)&((LomEv4ef340 *)(p))->f[0xf])
#define EVLINK EVNEXT(prev) = EVNEXT(n)
#else
#define EVF(p, i) p[i]
#define EVNEXT(p) (int *)p[0xf]
#define EVLINK prev[0xf] = n[0xf]
#endif
int E3Qu::spell_queue_pump()
{
    int *n, *prev = 0;
    int count;
    int local;
    if (net_packet_queue.ring_queue_count() != 0 && pend != 0)
        return 1;
    count = 0;
    n = pend;
    while (n != 0) {
        int *e = g_5aa12c.f485080(EVF(n, 9), 0x2f);
        int key = EVF(n, 0xd);
        if (key >= 0) {
            if (e != 0) {
                if (EVF(n, 10) < 0 || EVF(n, 10) >= e[( 38 )] || e[( ( ( lom_ix ( (EVF(n, 5) + 3) * 0x13) * 4 - 228 ) / 76 * 120 + 440 ) / 4 ) ] != key)
                    e = 0;
            }
            if (e == 0) {
                int *f = g_5aa12c.f44c0c0(key, &local);
                if (f != 0) {
                    e = f;
                    EVF(n, 10) = local;
                    EVF(n, 9) = lom_cld ( 8 , & ( e[( 20 )]) ) ;
                }
            }
        }
        if (e != 0 && e[(47)] > 0 && (~e[(24)] & 0x100) != 0 && ((ArmyUnit *)e)->army_slot_flag_419440() == 0) {
            count++;
            prev = n;
            n = EVNEXT(n);
            continue;
        }
        if (prev == 0)
            pend = EVNEXT(n);
        else
            EVLINK;
        if (n != 0)
            eng_dbg_free(n, eng_dbg_file, 0x3eb, 0);
        n = prev;
        if (prev == 0)
            n = pend;
    }
    if (count != 0)
        return 1;
    E3Rc *c = head;
    E3Rc *pq = 0;
    if (c == 0)
        return 0;
    do {
        E3Rc *nx = c->next;
        if (nx == 0) {
            spell_cast_data = *(E3Cp *)c;
            int a = c->a;
            lom_iptr b = c->b;
            if (pq == 0)
                head = 0;
            else
                pq->next = 0;
            if (c != 0)
                eng_dbg_free(c, eng_dbg_file, 0x3eb, 0);
            game_script_vm->exec_value(a, LOM_SVSTORED(b));
            return 1;
        }
        pq = c;
        c = nx;
    } while (c != 0);
    return 0;
}
