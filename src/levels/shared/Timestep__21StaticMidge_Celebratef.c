struct TimedState {
    unsigned char reserved[0x10];
    float remaining;
};

void Timestep__21StaticMidge_Celebratef(struct TimedState *state, float elapsed)
{
    float remaining = state->remaining - elapsed;
    state->remaining = remaining;
    if (remaining <= 0.0f)
        state->remaining = 0.0f;
}
