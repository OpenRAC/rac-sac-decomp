struct Moby;

struct Ratchet {
    unsigned char reserved_00[0x2A8];
    float timer_2a8;
    unsigned char reserved_2ac[4];
    float timer_2b0;
    float timer_2b4;
    unsigned char reserved_2b8[4];
    float timer_2bc;
    float timer_2c0;
    unsigned char reserved_2c4[0x7F0];
    short state;
    unsigned char reserved_ab6[0xDA];
    const struct Moby *backpack;
};

extern void *MOBY_GetMobyAnim__FPC4Moby(const struct Moby *moby);

void RATCHET_UpdateTimers__FP7RATCHETf(struct Ratchet *ratchet, float elapsed)
{
    float remaining = ratchet->timer_2a8 - elapsed;
    const struct Moby *backpack;

    ratchet->timer_2a8 = remaining;
    ratchet->timer_2b0 -= elapsed;
    ratchet->timer_2bc -= elapsed;
    ratchet->timer_2c0 -= elapsed;
    ratchet->timer_2b4 -= elapsed;
    if (remaining < 0.0f)
        ratchet->timer_2a8 = 0.0f;

    if (ratchet->state == 0) {
        backpack = ratchet->backpack;
        if (backpack != 0 && MOBY_GetMobyAnim__FPC4Moby(backpack) == 0 && ratchet->timer_2b0 < 0.0f)
            ratchet->timer_2b0 = 0.0f;
    }
    if (ratchet->timer_2bc <= 0.0f)
        ratchet->timer_2bc = 0.0f;
    if (ratchet->timer_2c0 <= 0.0f)
        ratchet->timer_2c0 = 0.0f;
    if (ratchet->timer_2b4 <= 0.0f)
        ratchet->timer_2b4 = 0.0f;
}
