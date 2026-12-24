/* AmmoTeleporter_ShouldTeleportAmmo__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns whether field 0x60 of the target is zero and the player has the gadget.
 */

typedef struct AmmoTeleporterState {
    void *effects; /* 0x00 */
    struct Moby *target; /* 0x04 */
    unsigned int gadget; /* 0x08 */
} AmmoTeleporterState;

typedef struct Moby {
    char pad_00[0x58];
    AmmoTeleporterState *state; /* 0x58 */
    char pad_5C[0x4];
    int unk_60; /* 0x60 */
} Moby;

extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);

int AmmoTeleporter_ShouldTeleportAmmo__FP4Moby(Moby *self)
{
    AmmoTeleporterState *state = self->state;

    if (state->target->unk_60 != 0) {
        return 0;
    }
    return GADGET_PlayerHasGadget__FUi(state->gadget) != 0;
}
