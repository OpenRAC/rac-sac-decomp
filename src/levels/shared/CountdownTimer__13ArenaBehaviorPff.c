struct TimerScale {
    unsigned char reserved[4];
    float scale;
};

struct ArenaBehavior {
    unsigned char reserved[4];
    unsigned int context_address;
};

void CountdownTimer__13ArenaBehaviorPff(const struct ArenaBehavior *behavior, float *timer, float elapsed)
{
    const struct TimerScale *control =
        (const struct TimerScale *)(behavior->context_address + 0x14);

    if (control != 0)
        elapsed *= control->scale;
    *timer -= elapsed;
}
