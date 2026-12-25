/* OmniKeyTile_CalculatePosition__FP4MobyP11OmniKeyTileii -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places a tile on the screen: x from its column, y from the height at
 * which it lands in that column.
 */

typedef struct OmniKeyState {
    char pad_000[0xAD8];
    int column_width;           /* 0xAD8 */
} OmniKeyState;

typedef struct Moby {
    char pad_00[0x58];
    OmniKeyState *state;        /* 0x58 */
} Moby;

typedef struct OmniKeyTile {
    int kind;                   /* 0x00 */
    float x;                    /* 0x04 */
    float y;                    /* 0x08 */
} OmniKeyTile;

extern int OmniKeyTile_GetLandingHeight__FP4Mobyii(Moby *moby, int row, int column);

void OmniKeyTile_CalculatePosition__FP4MobyP11OmniKeyTileii(Moby *moby, OmniKeyTile *tile, int row, int column)
{
    tile->x = moby->state->column_width * column + 0x60;
    tile->y = OmniKeyTile_GetLandingHeight__FP4Mobyii(moby, row, column);
}
