#include "lom_platform.h"

#define NOERR (-1)

static const lom_snet_model k_snet[] = {
    {101, 10, 0, 0x4b4, 1, {{9, -1}}},
    {102, 0, 1, NOERR, 0, {{0}}},
    {103, 1, 0, 0x4b4, 0, {{0}}},
    {104, 4, 0, 0x4b4, 1, {{3, 0}}},
    {105, 2, 1, 2, 0, {{0}}},
    {107, 4, 0, 0x4b4, 2, {{1, 0}, {3, 0}}},
    {109, 3, 0, 0x4b4, 3, {{0, -1}, {1, -1}, {2, 0}}},
    {113, 3, 0, 0x4b4, 0, {{0}}},
    {114, 1, 0, 0x4b4, 0, {{0}}},
    {116, 5, 0, 0x4b4, 0, {{0}}},
    {117, 5, 0, 0x4b4, 0, {{0}}},
    {118, 6, 0, 0x4b4, 1, {{5, -1}}},
    {121, 3, 0, 0x4b4, 2, {{1, 0}, {2, 0}}},
    {123, 2, 1, NOERR, 0, {{0}}},
    {127, 3, 0, 0x4b4, 0, {{0}}},
    {130, 1, 0, 0x57, 0, {{0}}},
    {301, 0, 1, NOERR, 0, {{0}}},
};

static volatile uint32_t g_calls;

const lom_snet_model *lom_snet_lookup(uint32_t ord)
{
    for (uint32_t i = 0; i < sizeof k_snet / sizeof k_snet[0]; i++)
        if (k_snet[i].ord == ord) return &k_snet[i];
    return 0;
}

uint32_t lom_snet_count(void) { return (uint32_t)(sizeof k_snet / sizeof k_snet[0]); }

const lom_snet_model *lom_snet_at(uint32_t i) { return i < lom_snet_count() ? &k_snet[i] : 0; }

int32_t lom_dp_create(void) { return LOM_DP_UNAVAILABLE; }

int32_t lom_dp_enumerate_count(void) { return 0; }

int32_t lom_dp_lobby_create(void) { return LOM_DP_OK; }

int32_t lom_dp_lobby_method(uint32_t slot)
{
    if (slot == 8) return LOM_DP_NOTLOBBIED;
    return LOM_DP_UNSUPPORTED;
}

uint32_t lom_net_calls(void) { return g_calls; }

void lom_net_note(void) { g_calls++; }

void lom_net_reset(void) { g_calls = 0; }
