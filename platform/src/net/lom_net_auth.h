#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* SHA-256 and HMAC-SHA256, here because the plain socket build links no crypto library. */
inline void lom_sha256(const uint8_t *p, size_t n, uint8_t out[32])
{
    static const uint32_t k[64] = {
        0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
        0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
        0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
        0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
        0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
        0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
        0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
        0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2 };
    uint32_t h[8] = { 0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19 };
    auto ror = [](uint32_t x, int s) { return x >> s | x << (32 - s); };
    size_t total = (n + 9 + 63) / 64 * 64;
    for (size_t at = 0; at < total; at += 64) {
        uint32_t w[64];
        for (int i = 0; i < 64; i++) {
            size_t j = at + i;
            uint8_t b = j < n ? p[j] : j == n ? 0x80 : j >= total - 8 ? uint8_t(uint64_t(n) * 8 >> (8 * (total - 1 - j))) : 0;
            if (i % 4 == 0)
                w[i / 4] = 0;
            w[i / 4] = w[i / 4] << 8 | b;
        }
        for (int i = 16; i < 64; i++)
            w[i] = w[i - 16] + w[i - 7] + (ror(w[i - 15], 7) ^ ror(w[i - 15], 18) ^ w[i - 15] >> 3) +
                   (ror(w[i - 2], 17) ^ ror(w[i - 2], 19) ^ w[i - 2] >> 10);
        uint32_t v[8];
        memcpy(v, h, sizeof v);
        for (int i = 0; i < 64; i++) {
            uint32_t a = v[0], e = v[4];
            uint32_t t = v[7] + (ror(e, 6) ^ ror(e, 11) ^ ror(e, 25)) + ((e & v[5]) ^ (~e & v[6])) + k[i] + w[i];
            uint32_t u = (ror(a, 2) ^ ror(a, 13) ^ ror(a, 22)) + ((a & v[1]) ^ (a & v[2]) ^ (v[1] & v[2]));
            memmove(v + 1, v, 7 * sizeof v[0]);
            v[4] += t;
            v[0] = t + u;
        }
        for (int i = 0; i < 8; i++)
            h[i] += v[i];
    }
    for (int i = 0; i < 32; i++)
        out[i] = uint8_t(h[i / 4] >> (24 - 8 * (i % 4)));
}

/* key is 16 bytes; data must have 64 writable bytes in front of it. */
inline void lom_hmac(const uint8_t key[16], uint8_t *data, size_t n, uint8_t out[32])
{
    uint8_t outer[96];
    for (int i = 0; i < 64; i++) {
        data[i - 64] = uint8_t((i < 16 ? key[i] : 0) ^ 0x36);
        outer[i] = uint8_t((i < 16 ? key[i] : 0) ^ 0x5c);
    }
    lom_sha256(data - 64, n + 64, outer + 64);
    lom_sha256(outer, sizeof outer, out);
}
