#pragma once

struct TileMatches {
    int cnt;
    char lom_gap_0[4]; int p4;
    int *vals;
};

struct __attribute__((aligned(8))) TileDefs {
    char b[0x28];
    int lookup(int tile) __asm__("__ZN4G11L15list_get_508f10Ei");
    char lom_gap_0[32];
    TileMatches *f509280(int, int *) __asm__("__ZN5G11Tm25tileset_calculate_matchesEiPi");
    TileMatches *tileset_self_match(int) __asm__("__ZN5E4Ts218tileset_self_matchEi");
    int f509570(TileMatches *) __asm__("__ZN1S1fEP1T");
};
