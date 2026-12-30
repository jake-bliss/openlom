#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/hud_time.h"
struct D3Pk489b70 {
    int id;
    char t;
    char p5;
    char c6;
    char c7;
    char pad8[0xe];
    unsigned char f16;
};
struct D3Cn489b70 {
    char p0[0x100];
    int f100;
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
};
struct D3Ent489b70 {
    char p0[4];
    unsigned f4;
};
struct D3Ph489b70 {
    char p0[0x232a4];
    char lom_gap_0[1428]; int f232a4;
    char pad[0x25644 - 0x232a8];
    char lom_gap_1[336]; char f25644[1];
    char pad2[0x2a63c - 0x25645];
    char lom_gap_2[11656]; int f2a63c;
    char pad3[0x4d39c - 0x2a640];
    char lom_gap_3[13800]; D3Cn489b70 *f4d39c;
    int f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv");
    int f489b50(unsigned a) __asm__("__lom_abi_f051297fea");
    int net_packet_send(D3Pk489b70 *m);
    void f489a30(D3Pk489b70 *m, int i) __asm__("__ZN6G5GsAS25net_packet_send_to_playerEPii");
    void f5047d0(const char *s) __asm__("__ZN4G10N10nop_5047d0Ei");
};
struct D3Sub489b70 {
    int f481c20(D3Pk489b70 *m) __asm__("__ZN6G5Gs1112net_chk_pairEPi");
};
struct D3Mp489b70 {
    void f48c9e0() __asm__("__ZN5G5PkO16net_packet_stampEv");
    D3Ent489b70 *f48c2b0() __asm__("__ZN5G5PkF23net_packet_timing_blockEv");
    unsigned f48cb80() __asm__("__ZN5G5PkM19net_packet_ack_maskEv");
};
extern int g_55b570;
extern D3Cn489b70 *network_session;
extern int g_5835dc;
extern char s_55c008_0055c008[];
#define D3N(this) (*(int *)((char *)(this) + 0x4d39c) == 0 || (n = *(int *)(*(int *)((char *)(this) + 0x4d39c) + 0x100)) < 1 ? 1 : n)
int D3Ph489b70::net_packet_send(D3Pk489b70 *m)
{
    int i, n, k;
    unsigned u;
    D3Ent489b70 *e;
    if (m->c6 == -1 && m->t != '=') {
        g_55b570 = g_55b570 + 1;
        if (network_session != 0)
            i = network_session->net_local_computer_id();
        else
            i = 1;
        m->id = g_55b570 * 0x100 + i;
        m->c7 = (char)f48a400();
    }
    if (f48a400() == 2) {
        if (m->t != '=')
            m->c7 = (char)f48a400();
        if (((D3Sub489b70 *)f25644)->f481c20(m) == 0)
            goto fail;
    }
    u = this->f489b50((unsigned char)m->t);
    if ((int)u > 0) {
    do {
        u = u - 1;
        if (u < 0x15)
            break;
    } while (((char *)m)[u] == 0);
    *(int *)((char *)m + 0x101) = u + 1;
    if (m->c6 == -1) {
        if (m->t != '=' && m->t == 0x1f && m->c7 == 2)
            m->c7 = 1;
        ((D3Mp489b70 *)m)->f48c9e0();
    }
    if (m->t == ':')
        f2a63c = m->id;
    m->c6 = -1;
    e = ((D3Mp489b70 *)m)->f48c2b0();
    if (e != 0) {
        u = ((D3Mp489b70 *)m)->f48cb80();
        e->f4 = e->f4 & u;
    }
    switch ((unsigned char)m->t) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
    case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
    case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
    case 26: case 27: case 28: case 29: case 30:
    case '#': case '$': case '%': case '&': case '\'': case '(': case ')':
    case '*': case '+': case ',': case '-': case '.': case '/': case '0':
    case '1': case '2': case '3': case '4': case '5': case '6': case '7':
    case '8': case '9': case ':': case ';': case '<': case 'C': case 'D':
    case 'E': case 'F': case 'G':
        if (g_5835dc != 0 || f48a400() == 0) {
            i = f4d39c != 0 ? f4d39c->net_local_computer_id() : 1;
            f489a30(m, i);
            return 1;
        }
        i = 1;
        while (1) {
            if (i > (lom_cld(8, (int *)((char *)(this) + (343536))) == 0 || (n = *(int *)(lom_cld(8, &PF(this, int, 343536)) + 0x100)) < 1 ? 1 : n))
                break;
            f489a30(m, i);
            i = i + 1;
        }
        break;
    case '!': case '"': case '>': case '?': case '@': case 'A': case 'B':
    case 'I': case 'K': case 'L': case 'M': case 'Q': case 'R': case 'S':
    case 'T': case 'U': case 'V': case 'W': case 'X': case 'Y': case '\\':
    case '_': case '`':
        i = 1;
        while (1) {
            if (i > (lom_cld(8, (int *)((char *)(this) + (343536))) == 0 || (n = *(int *)(lom_cld(8, &PF(this, int, 343536)) + 0x100)) < 1 ? 1 : n))
                break;
            f489a30(m, i);
            i = i + 1;
        }
        break;
    case '=': case 'O': case 'P': case 'Z': case '[': case '^': case 'a':
        i = 1;
        while (1) {
            if (i > (lom_cld(8, (int *)((char *)(this) + (343536))) == 0 || (n = *(int *)(lom_cld(8, &PF(this, int, 343536)) + 0x100)) < 1 ? 1 : n))
                break;
            n = f4d39c != 0 ? f4d39c->net_local_computer_id() : 1;
            if (i != n)
                f489a30(m, i);
            i = i + 1;
        }
        break;
    case 0x1f:
        if (m->f16 != 0) {
            f489a30(m, m->f16);
            return 1;
        }
        i = 1;
        while (1) {
            if (i > (lom_cld(8, (int *)((char *)(this) + (343536))) == 0 || (n = *(int *)(lom_cld(8, &PF(this, int, 343536)) + 0x100)) < 1 ? 1 : n))
                break;
            n = f4d39c != 0 ? f4d39c->net_local_computer_id() : 1;
            if (i != n)
                f489a30(m, i);
            i = i + 1;
        }
        break;
    case ' ': case 'H': case 'N': case ']':
        f489a30(m, 1);
        break;
    }
        return 1;
    }
    f5047d0(s_55c008_0055c008);
fail:
    return 0;
}
