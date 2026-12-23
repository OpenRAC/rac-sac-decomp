/* Lvl07Gear_Rise__FP4Mobyb -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets a lowered gear rise again: at once to its raised height, or by starting
 * the rising motion.
 */

typedef struct GearParams {
    char pad_00[0x8];
    int unk_08;                 /* 0x08 */
} GearParams;

typedef struct GearState {
    char pad_00[0x60];
    float raisedHeight;         /* 0x60 */
} GearState;

typedef struct Moby {
    char pad_00[0x34];
    float height;               /* 0x34 */
    char pad_38[0x45 - 0x38];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x54 - 0x46];
    GearParams *params;         /* 0x54 */
    GearState *state;           /* 0x58 */
} Moby;

extern void Lvl07Gear_Moved__FP4Moby(Moby *moby);

void Lvl07Gear_Rise__FP4Mobyb(Moby *self, int immediate)
{
    if (self->mode == 3) {
        if (immediate) {
            GearState *state = self->state;
            GearParams *params = self->params;

            self->height = state->raisedHeight;
            self->mode = 0;
            params->unk_08 = 0;
            Lvl07Gear_Moved__FP4Moby(self);
        } else {
            self->mode = 4;
        }
    }
}
