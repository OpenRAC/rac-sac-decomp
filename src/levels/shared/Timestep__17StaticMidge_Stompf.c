struct TimedState {
    unsigned char reserved[0x2C];
    float remaining;
};

void Timestep__17StaticMidge_Stompf(struct TimedState *state, float elapsed)
{
    float remaining = state->remaining - elapsed;
    state->remaining = remaining;
    if (remaining <= 0.0f)
        state->remaining = 0.0f;
}
