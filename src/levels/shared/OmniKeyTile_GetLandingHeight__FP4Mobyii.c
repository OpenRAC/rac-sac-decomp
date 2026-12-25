/* OmniKeyTile_GetLandingHeight__FP4Mobyii -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the screen height at which a tile lands: the start of the stack
 * less 19 units for each tile already below it.
 */

typedef struct OmniKeyStack {
    int num_tiles;              /* 0x00 */
    char pad_04[0xE0];
} OmniKeyStack;

typedef struct OmniKeyState {
    char pad_000[0x2B8];
    OmniKeyStack stacks[9];     /* 0x2B8 */
} OmniKeyState;

typedef struct Moby {
    char pad_00[0x58];
    OmniKeyState *state;        /* 0x58 */
} Moby;

extern int OmniKeyTile_GetStackStartHeight__Fv(void);

int OmniKeyTile_GetLandingHeight__FP4Mobyii(Moby *moby, int row, int column)
{
    int num_tiles = moby->state->stacks[column].num_tiles;

    return OmniKeyTile_GetStackStartHeight__Fv() - (row + num_tiles) * 19;
}
