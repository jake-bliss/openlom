#pragma once

struct G5PkF {
    void net_packet_timing_block() __asm__("__ZN5G5PkF23net_packet_timing_blockEv");
    unsigned net_packet_is_ready() __asm__("__ZN5G5PkJ19net_packet_is_readyEv");
    int net_packet_handle() __asm__("__ZN4N8Pk17net_packet_handleEv");
    void net_tick_note_48c050() __asm__("__ZN5G5PkG20net_tick_note_48c050Ev");
    int net_packet_merge_ack() __asm__("__ZN5G5PkN20net_packet_merge_ackEv");
    void net_packet_send_ack() __asm__("__ZN5G5PkK19net_packet_send_ackEv");
};
