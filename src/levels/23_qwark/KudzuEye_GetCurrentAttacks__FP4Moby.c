/* KudzuEye_GetCurrentAttacks__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the set of attacks the eye may use in its current stage.
 */

typedef struct KudzuEyeState {
    char pad_000[0x194];
    int pattern;                    /* 0x194 */
    char pad_198[0x10];
    unsigned char stage;            /* 0x1A8 */
} KudzuEyeState;

typedef struct Moby {
    char pad_00[0x58];
    KudzuEyeState *state;           /* 0x58 */
} Moby;

int KudzuEye_GetCurrentAttacks__FP4Moby(Moby *self)
{
    KudzuEyeState *state = self->state;

    if (state->stage == 0)
        return 5;
    if (state->stage == 1)
        return 6;
    if (state->stage == 2) {
        if (state->pattern == 1)
            return 6;
        if (state->pattern == 0)
            return 5;
        return 4;
    }
    return 0;
}
