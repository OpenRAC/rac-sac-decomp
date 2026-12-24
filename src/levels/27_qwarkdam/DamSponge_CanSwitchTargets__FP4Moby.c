/* DamSponge_CanSwitchTargets__FP4Moby -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether an active sponge is free to pick another target.
 */

typedef struct DamSpongeState {
    char pad_00[0x64];
    unsigned char canSwitch;        /* 0x64 */
} DamSpongeState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    DamSpongeState *state;          /* 0x58 */
} Moby;

int DamSponge_CanSwitchTargets__FP4Moby(Moby *self)
{
    DamSpongeState *state = self->state;

    if (self->mode == 1) {
        return state->canSwitch != 0;
    }
    return 0;
}
