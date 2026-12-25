/* Mine_UpdateMeshGroup__FP4MobyUi -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the mesh groups of the mine that fit its form: groups 1 and 3
 * for form 3, groups 0 and 2 for the other forms. Groups 2 and 3 are shown from
 * level 3 on only. Form 4 leaves the groups alone.
 */

typedef struct MineState {
    char pad_00[0x40];
    unsigned int level;             /* 0x40 */
} MineState;

typedef struct Moby {
    char pad_00[0x58];
    MineState *state;               /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int show);

void Mine_UpdateMeshGroup__FP4MobyUi(Moby *moby, unsigned int form)
{
    MineState *state = moby->state;

    if (form != 4) {
        int upgraded = state->level >= 3;
        int alternate = form == 3;

        MOBY_SetGroupVisibilityMask__FPUsUcb(&moby->drawFlags, 0, !alternate);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&moby->drawFlags, 1, alternate);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&moby->drawFlags, 2, !alternate && upgraded);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&moby->drawFlags, 3, alternate && upgraded);
    }
}
