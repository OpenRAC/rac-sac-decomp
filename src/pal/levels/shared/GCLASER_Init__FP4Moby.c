/* GCLASER_Init__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Prepares a laser of the giant ship: no beam, no sound, full range.
 */

typedef struct LaserState {
    int beam[10];                   /* 0x00 */
    int impact;                     /* 0x28 */
    char firing;                    /* 0x2C */
    char pad_2D[3];
    int target;                     /* 0x30 */
    int hits;                       /* 0x34 */
    char pad_38[8];
    int sound;                      /* 0x40 */
} LaserState;

typedef struct Moby {
    char pad_00[0x45];
    char mode;                      /* 0x45 */
    char pad_46[0x12];
    LaserState *state;              /* 0x58 */
    char pad_5C[0x14];
    float range;                    /* 0x70 */
} Moby;

typedef struct SoundHandle {
    int value;                      /* 0x00 */
} SoundHandle;

extern SoundHandle G_invalidSoundHandle;

int GCLASER_Init__FP4Moby(Moby *self)
{
    LaserState *state = self->state;

    self->range = 125.0f;
    self->mode = 0;
    state->target = 0;
    state->beam[0] = 0;
    state->beam[1] = 0;
    state->beam[2] = 0;
    state->beam[3] = 0;
    state->beam[4] = 0;
    state->beam[5] = 0;
    state->beam[6] = 0;
    state->beam[7] = 0;
    state->beam[8] = 0;
    state->beam[9] = 0;
    state->hits = 0;
    state->firing = 0;
    state->sound = G_invalidSoundHandle.value;
    return 1;
}
