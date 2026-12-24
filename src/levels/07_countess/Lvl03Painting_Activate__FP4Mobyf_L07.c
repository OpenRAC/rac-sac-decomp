/* Lvl03Painting_Activate__FP4Mobyf -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the painting: resets its phase and time, and keeps the given value and
 * one read from the object it is tied to.
 */

typedef struct PaintingTarget {
    char pad_00[0x38];
    float unk_38;                   /* 0x38 */
} PaintingTarget;

typedef struct PaintingParams {
    PaintingTarget *target;         /* 0x00 */
} PaintingParams;

typedef struct PaintingState {
    char pad_00[0x4];
    float unk_04;                   /* 0x04 */
    char pad_08[0x4];
    float unk_0C;                   /* 0x0C */
} PaintingState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    PaintingParams *params;         /* 0x54 */
    PaintingState *state;           /* 0x58 */
    char pad_5C[0x14];
    float time;                     /* 0x70 */
} Moby;

void Lvl03Painting_Activate__FP4Mobyf(Moby *self, float value)
{
    PaintingState *state = self->state;
    PaintingParams *params;

    self->mode = 1;
    self->time = 0.0f;
    self->phase = 0;
    params = self->params;
    state->unk_0C = value;
    state->unk_04 = params->target->unk_38;
}
