/* Arena1CellblockCtrl_Stop__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a moving elevator begin its last stretch by clearing the floors left to pass.
 * Returns 1 when it is not in mode 2, 0 otherwise. The floors left are tested before being cleared,
 * although clearing them always would do the same.
 */

typedef struct CellblockState {
    char pad_00[0x14];
    int floorsLeft;                 /* 0x14 */
} CellblockState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    CellblockState *state;          /* 0x58 */
} Moby;

int Arena1CellblockCtrl_Stop__FP4Moby(Moby *self)
{
    CellblockState *state;

    if (self->mode != 2) {
        return 1;
    }
    state = self->state;
    if (state->floorsLeft != 0) {
        state->floorsLeft = 0;
    }
    return 0;
}
