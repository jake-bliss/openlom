#pragma once
#include <stddef.h>
#include <stdint.h>

enum { LOM_NET_PEER_UP = 1, LOM_NET_PEER_DOWN = 2, LOM_NET_STATE = 3, LOM_NET_ACK = 4, LOM_NET_RESEND = 5, LOM_NET_BYE = 6, LOM_NET_DEFEATED = 7, LOM_NET_HELLO = 8, LOM_NET_SIGNAL = 9, LOM_NET_ROUTE = 10, LOM_NET_SEAT_TAKEN = 11, LOM_NET_SEAT_MOVED = 12, LOM_NET_SEAT_CHANGED = 13, LOM_NET_KEEP_SEAT = 14 };
enum { LOM_NET_MAX_PAYLOAD = 8 * 1024 * 1024 };

#define LOM_NET_DEFAULT_SERVICE "wss://play.lordsofmagic.net"

typedef void (*lom_net_on_message)(int type, const uint8_t *data, size_t size);

struct lom_net_transport {
    int (*open)(const char *service, const char *room, int seat, const char *token, int move);
    int (*send)(int type, const uint8_t *data, size_t size);
    int (*poll)(lom_net_on_message on_message);
    void (*close)(void);
};

extern const struct lom_net_transport lom_net_ws;
extern const struct lom_net_transport lom_net_rtc;

#ifdef LOM_RTC
/* Set before open to go through the service only, so the other player never learns this machine's address. */
extern bool lom_net_rtc_hide;
/* For the package test: drops the direct link and stays on the service. */
void lom_net_rtc_undirect(void);
bool lom_net_rtc_direct(void);
bool lom_net_rtc_up(void);
#endif
