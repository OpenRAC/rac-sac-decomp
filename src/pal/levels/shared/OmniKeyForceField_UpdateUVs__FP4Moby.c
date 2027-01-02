/* OmniKeyForceField_UpdateUVs__FP4Moby -- 380 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Scrolls the two texture layers of the force field and keeps their offsets
 * between zero and one.
 */

typedef struct ForceFieldState {
    char pad_00[0x54];
    float u0;                       /* 0x54 */
    float v0;                       /* 0x58 */
    float u1;                       /* 0x5C */
    float v1;                       /* 0x60 */
} ForceFieldState;

typedef struct Moby {
    char pad_00[0x58];
    ForceFieldState *state;         /* 0x58 */
} Moby;

/* Brings a value back between two limits and returns it. */
static __inline__ float Wrap(float *value, float low, float high)
{
    float current = *value;

    if (current < low)
        current = *value = high - (low - current);
    else if (current > high)
        current = *value = current - high + low;
    return current;
}

void OmniKeyForceField_UpdateUVs__FP4Moby(Moby *self)
{
    ForceFieldState *state = self->state;

    state->u0 += 0.06f * (1.0f / 50.0f);
    state->v0 += -0.18f * (1.0f / 50.0f);
    state->u1 += 0.0f * (1.0f / 50.0f);
    state->v1 += 0.48f * (1.0f / 50.0f);
    Wrap(&state->u0, 0.0f, 1.0f);
    Wrap(&state->v0, 0.0f, 1.0f);
    Wrap(&state->u1, 0.0f, 1.0f);
    Wrap(&state->v1, 0.0f, 1.0f);
}
