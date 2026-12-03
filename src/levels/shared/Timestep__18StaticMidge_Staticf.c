struct TimedState {
    unsigned char reserved[0x34];
    float remaining;
};

void Timestep__18StaticMidge_Staticf(struct TimedState *state, float elapsed)
{
    float remaining = state->remaining - elapsed;
    state->remaining = remaining;
    if (remaining <= 0.0f)
        state->remaining = 0.0f;
}
