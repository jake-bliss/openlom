#include "lom_net_state.h"
#include "lom_net_auth.h"

#include <cstring>

static const uint32_t MAGIC = 0x324d4f4cu;

void proof(const uint8_t key[KEY], int sender, const uint8_t *receiver_nonce, const uint8_t *sender_nonce, uint8_t out[MAC])
{
    uint8_t m[64 + 1 + 2 * KEY];
    m[64] = uint8_t(sender);
    std::memcpy(m + 65, receiver_nonce, KEY);
    std::memcpy(m + 65 + KEY, sender_nonce, KEY);
    lom_hmac(key, m + 64, 1 + 2 * KEY, out);
}

static void state_mac(const uint8_t key[KEY], const uint8_t *p, size_t size, uint8_t out[MAC])
{
    std::vector<uint8_t> m(64 + size);
    std::memcpy(m.data() + 64, p, size);
    lom_hmac(key, m.data() + 64, size, out);
}

bool same(const uint8_t *a, const uint8_t *b, size_t n)
{
    uint8_t d = 0;
    for (size_t i = 0; i < n; i++)
        d |= a[i] ^ b[i];
    return !d;
}

std::vector<uint8_t> state_bytes(const uint8_t key[KEY], const StateHead &head, const std::vector<uint8_t> &save)
{
    std::vector<uint8_t> m;
    put32(m, MAGIC);
    put32(m, head.epoch);
    put32(m, head.seed);
    put32(m, head.hold);
    put32(m, head.term);
    put64(m, head.hash);
    put64(m, save.size());
    put32(m, head.offered);
    m.insert(m.end(), save.begin(), save.end());
    uint8_t mac[MAC];
    state_mac(key, m.data(), m.size(), mac);
    m.insert(m.end(), mac, mac + MAC);
    return m;
}

bool state_framed(const uint8_t *p, size_t size)
{
    return size >= STATE_HEAD + MAC && get32(p) == MAGIC && get64(p + 28) == size - STATE_HEAD - MAC;
}

bool state_signed(const uint8_t key[KEY], const uint8_t *p, size_t size)
{
    uint8_t mac[MAC];
    state_mac(key, p, size, mac);
    return same(mac, p + size, MAC);
}

StateHead read_state_head(const uint8_t *p)
{
    return { get32(p + 4), get32(p + 8), get32(p + 12), get32(p + 16), get64(p + 20), get32(p + 36) };
}
