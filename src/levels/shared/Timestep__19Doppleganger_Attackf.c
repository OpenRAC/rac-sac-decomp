struct TimedState {
    unsigned char reserved[0xC];
    float remaining;
};

void Timestep__19Doppleganger_Attackf(struct TimedState *state, float elapsed)
{
    float remaining = state->remaining - elapsed;
    state->remaining = remaining;
    if (remaining <= 0.0f)
        state->remaining = 0.0f;
}
