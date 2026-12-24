/* DamSponge_SetTarget__FP4MobyT0 -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives an active sponge the enemy it has to attack.
 */

struct Moby;

typedef struct DamSpongeState {
    char pad_00[0x54];
    struct Moby *target;            /* 0x54 */
} DamSpongeState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    DamSpongeState *state;          /* 0x58 */
} Moby;

void DamSponge_SetTarget__FP4MobyT0(Moby *self, Moby *target)
{
    DamSpongeState *state = self->state;

    if (self->mode == 1) {
        state->target = target;
    }
}
