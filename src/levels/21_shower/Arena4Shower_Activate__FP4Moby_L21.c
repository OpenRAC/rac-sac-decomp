/* Arena4Shower_Activate__FP4Moby -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes an inactive shower ready for use and clears its switched-off flag.
 */

typedef struct ShowerState {
    char pad_00[0x54];
    unsigned char switchedOff;      /* 0x54 */
} ShowerState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    ShowerState *state;             /* 0x58 */
} Moby;

void Arena4Shower_Activate__FP4Moby(Moby *self)
{
    ShowerState *state = self->state;

    if (self->mode == 0) {
        self->mode = 1;
    }
    state->switchedOff = 0;
}
