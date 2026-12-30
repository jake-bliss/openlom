#pragma once
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <vector>

/* What the session, the greeting and the kept match agree on. */
enum { PROTOCOL = 7, VERSION_FIELD = 24, KEY = 16, MAC = 32 };

#define SAY(...) (std::fprintf(stderr, "netplay: " __VA_ARGS__), std::fputc('\n', stderr))

inline void put32(std::vector<uint8_t> &to, uint32_t v)
{
    for (int i = 0; i < 4; i++)
        to.push_back(uint8_t(v >> (8 * i)));
}

inline void put64(std::vector<uint8_t> &to, uint64_t v)
{
    for (int i = 0; i < 8; i++)
        to.push_back(uint8_t(v >> (8 * i)));
}

inline uint32_t get32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | uint32_t(p[3]) << 24; }
inline uint64_t get64(const uint8_t *p) { return get32(p) | uint64_t(get32(p + 4)) << 32; }

inline double now_ms()
{
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count();
}
