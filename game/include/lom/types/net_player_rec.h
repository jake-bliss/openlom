#pragma once
#pragma pack(push, 1)
struct NetPlayerRec {
    int dpid;
    int idx;
    char name[0x19];
    int f21;
};
#pragma pack(pop)
static_assert(sizeof(NetPlayerRec) == 0x25, "");
/* The session's four records follow its vtable and two ints, and n counts from 1. */
inline NetPlayerRec *lom_net_player(void *session, int n) { return (NetPlayerRec *)((char *)session + 16) + (n - 1); }
