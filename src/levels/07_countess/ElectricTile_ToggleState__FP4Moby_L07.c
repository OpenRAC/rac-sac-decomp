/* ElectricTile_ToggleState__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the tile between its two running modes and restarts the spark
 * timer when it goes from the first to the second.
 */

typedef struct TileState {
    char pad_00[0x30];
    int timer;                      /* 0x30 */
} TileState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    TileState *state;               /* 0x58 */
} Moby;

void ElectricTile_ToggleState__FP4Moby(Moby *self)
{
    TileState *state = self->state;

    if (self->mode == 1) {
        state->timer = 0;
        self->mode = 2;
    } else if (self->mode == 2) {
        self->mode = 1;
    }
}
