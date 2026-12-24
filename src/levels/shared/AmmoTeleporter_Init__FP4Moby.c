/* AmmoTeleporter_Init__FP4Moby -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the state of the teleporter and reports success.
 */

typedef struct AmmoTeleporterState {
    void *effects; /* 0x00 */
    struct Moby *target; /* 0x04 */
    unsigned int gadget; /* 0x08 */
    int unk_0C; /* 0x0C */
    unsigned char unk_10; /* 0x10 */
} AmmoTeleporterState;

typedef struct Moby {
    char pad_00[0x58];
    AmmoTeleporterState *state; /* 0x58 */
} Moby;

int AmmoTeleporter_Init__FP4Moby(Moby *self)
{
    AmmoTeleporterState *state = self->state;

    state->unk_10 = 0;
    state->target = 0;
    state->unk_0C = 0;
    state->effects = 0;
    return 1;
}
