/* Doppleganger_UpdateMeshGroup__FP4Moby -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the mesh groups of the disguise or those of the revealed doppleganger.
 */

typedef struct DopplegangerState {
    char pad_00[0x3D];
    unsigned char revealed; /* 0x3D */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x58];
    DopplegangerState *state; /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags; /* 0x74 */
} Moby;

extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int visible);

void Doppleganger_UpdateMeshGroup__FP4Moby(Moby *self)
{
    DopplegangerState *state = self->state;

    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 0, state->revealed ^ 1);
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 1, state->revealed ^ 1);
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 2, state->revealed ^ 1);
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 3, state->revealed);
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 4, state->revealed);
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 5, state->revealed);
}
