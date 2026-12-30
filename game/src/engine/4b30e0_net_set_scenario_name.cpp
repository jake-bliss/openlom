#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#pragma pack(push, 1)
struct G7R5 {
    int a;
    char b;
};
struct G7LRec {
    G7R5 u[8];
    int w28;
    char c2c;
    int v2d;
    char c31;
    char rest[0xa4 - 0x32];
};
#pragma pack(pop)
void G7Lv::net_set_scenario_name(char *name)
{
    int ok;
    G7Nw2 *n = (G7Nw2 *)network_session;
    if (n == 0) ok = 1;
    else {
        int v = n->f390;
        ok = v == n->net_local_computer_id();
    }
    if (ok) {
        char *d = (char *)this + 0x32;
        if (strncmp(d, name, 0x32) != 0) {
            strncpy(d, name, 0x32);
            char *q = (char *)this + 0x2d;
            if (*q != 0) {
                char *nm = net_get_scenario_path();
                if (nm != 0) {
                    G7LRec r;
                    char tail[0x240];
                    if (((G7GsB *)&g_state)->f483010(nm, &r, tail) != 0) {
                        G7R5 *o = (G7R5 *)this;
                        o[0] = r.u[0];
                        o[1] = r.u[1];
                        o[2] = r.u[2];
                        o[3] = r.u[3];
                        o[4] = r.u[4];
                        o[5] = r.u[5];
                        o[6] = r.u[6];
                        o[7] = r.u[7];
                        net_option_set_value(8, r.w28, 0);
                        *(int *)q = r.v2d;
                        (LOM_UNSHIFTED("src/eng/4b30e0_net_set_scenario_name.cpp:47: []: object of unknown layout"), q[4]) = r.c31;
                        if (*(int *)&g_state >= 0x63) {
                            for (int i = 0; i < 16; i++)
                                ((G7GsB *)&g_state)->net_post_assign_leader_packet(i, -1);
                            char *p = tail + 4;
                            for (int j = 0; j < 16; j++) {
                                ((G7GsB *)&g_state)->net_post_assign_leader_packet(j, *(int *)(p - 4));
                                ((G7GsB *)&g_state)->player_send_set_name(j, p);
                                p += 0x24;
                            }
                        }
                    }
                }
            }
            ((G7GsB *)&g_state)->net_send_options_packet();
        }
    }
}
