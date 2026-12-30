#pragma once
#include "lom_net_wire.h"

#include <cstddef>

/* A turn as it is sent: STATE_HEAD bytes, the save, then MAC bytes over both. */
enum { STATE_HEAD = 40 };
struct StateHead {
    uint32_t epoch, seed, hold, term;
    uint64_t hash;
    uint32_t offered;
};

std::vector<uint8_t> state_bytes(const uint8_t key[KEY], const StateHead &head, const std::vector<uint8_t> &save);
/** Whether the bytes are a turn of the length they claim. */
bool state_framed(const uint8_t *p, size_t size);
/** size leaves out the MAC that follows. */
bool state_signed(const uint8_t key[KEY], const uint8_t *p, size_t size);
StateHead read_state_head(const uint8_t *p);
/** Proof that the sender holds the match's secret and has heard the receiver's own number for this connection. */
void proof(const uint8_t key[KEY], int sender, const uint8_t *receiver_nonce, const uint8_t *sender_nonce, uint8_t out[MAC]);
bool same(const uint8_t *a, const uint8_t *b, size_t n);
