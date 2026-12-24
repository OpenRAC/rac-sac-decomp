/* Arena4Dryer_Activate__FP4Moby -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes an idle dryer ready for use and clears its request to switch off.
 */

typedef struct DryerState {
    char pad_00[0xE0];
    unsigned char deactivated;      /* 0xE0 */
} DryerState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    DryerState *state;              /* 0x58 */
} Moby;

void Arena4Dryer_Activate__FP4Moby(Moby *self)
{
    DryerState *state = self->state;

    if (self->mode == 0)
        self->mode = 1;
    state->deactivated = 0;
}
